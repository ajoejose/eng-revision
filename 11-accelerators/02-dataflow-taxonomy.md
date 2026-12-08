---
title: "Dataflow taxonomy"
tier: core
crash: 1w
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Dataflow taxonomy

> **Prereqs:** [why accelerators](01-why-accelerators.md), [tiling](../15-kernels-hpc/02-tiling-and-blocking.md), [energy and power](../02-computer-architecture/13-energy-and-power.md) · **Home of:** dataflow taxonomy, spatial vs temporal architectures · **Used by:** [TPU](06-tpu-and-systolic-arrays.md), [AIE](04-aie-architecture.md), [XDNA](05-xdna-npu.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- A **dataflow** says which operand stays put in a processing element while others stream past, to maximise reuse.
- **Weight-stationary**: weights stay in PEs, activations stream (TPU-style systolic arrays). **Output-stationary**: partial sums stay until complete. **Input-stationary**: inputs stay.
- **Row-stationary** (Eyeriss) balances reuse of all three for convolutions.
- **Spatial** architectures map different operations to different units with data flowing between them (AIE graphs, Cerebras); **temporal** ones time-multiplex the same units (GPUs).
- The best dataflow depends on layer shapes; mapping-space search and cost models (Timeloop, MAESTRO) choose it.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Weight- vs output-stationary?* — Weight-stationary keeps weights in each PE and streams inputs, reusing weights; output-stationary accumulates each output in place, avoiding partial-sum traffic.
2. *Spatial vs temporal architecture?* — Spatial: computation is laid out across hardware with data streaming between units. Temporal: the same units run different work over time with data going through shared memory.
3. *Why does dataflow choice matter?* — It decides which data is reused locally and which moves, and data movement dominates energy and often time.

</details>
<!-- p0:end -->

---

## Why it exists

An accelerator is an array of processing elements (PEs) with small local storage. Every operand of a matmul or convolution (weights, inputs, partial sums) is reused many times, and each reuse served locally instead of from a larger memory saves energy and bandwidth. A **dataflow** is the decision about which operand stays put in each PE and which ones move. It's the main design choice in accelerator architecture, and it shapes how compilers must map layers onto the hardware.

## Mental model

An assembly line of workers (PEs). You can give each worker one tool to keep (stationary) while parts flow past, or keep the part at one station while different tools are brought to it. Whatever stays put is reused cheaply; whatever moves costs transport.

```
 Weight-stationary            Output-stationary            Row-stationary
 (weights fixed in PEs)       (partial sums fixed)         (1-D conv rows fixed)
   in → [w][w][w] → psum        a → [c][c][c]                 filter rows + input rows
   in → [w][w][w] → psum        a → [c][c][c]                 mapped to PE rows/diagonals,
   in → [w][w][w] → psum           ↑  ↑  ↑                    reuse spread across all three
                                   b  b  b
```

**Where the analogy breaks:** real mappings tile loops at several levels, and a PE array can switch dataflow between layers if the compiler and interconnect allow it.

## Core concepts

### 1. The three operands and their reuse
For C = A·B: each A element is used N times, each B element M times, each C element accumulated K times. A dataflow chooses which reuse to capture inside PEs; the others must come from buffers or the network.

### 2. The classic dataflows
- **Weight-stationary (WS):** weights preloaded into PEs; activations stream through; partial sums move to neighbours. Good when weights are reused across many inputs (large batch or spatial size). Classic TPU systolic arrays.
- **Output-stationary (OS):** each PE accumulates one output until done; inputs and weights stream in. Minimises partial-sum traffic; natural for GEMM micro-kernels and many NPUs.
- **Input-stationary (IS):** inputs stay; weights stream. Useful when inputs are reused more than weights.
- **Row-stationary (RS, Eyeriss):** maps rows of filters and inputs so all three kinds of reuse are captured partly; built for convolutions.
- **No local reuse (NLR):** everything comes from a shared buffer; simple, energy-hungry.

### 3. Spatial vs temporal architectures
- **Temporal** (GPUs, CPUs): the same units run different instructions over time; data goes through register files and shared memories. Flexible, with control overhead.
- **Spatial** (AIE, Cerebras, systolic arrays, FPGAs): computation is laid out across hardware and data streams between units. Efficient for regular workloads, but mapping becomes a placement and routing problem for the compiler.

### 4. Mapping: tiling + loop order + parallelisation
A mapping says, for each memory level, which loops are tiled, in which order, and which are spread across PEs. The same layer on the same hardware can differ by several times in energy and speed depending on mapping. Tools like **Timeloop** and **MAESTRO** model the cost of a mapping and search the space.

### 5. Running example: one GEMM on a 4×4 array
Output-stationary: give each PE one C element of a 4×4 output tile; stream rows of A from the left and columns of B from the top; after K steps each PE holds its result. Weight-stationary: preload a 4×4 block of B; stream rows of A; partial sums flow down columns and leave at the bottom. Same FLOPs; different operand travelling the network.

### 🔬 P2: Mapping-space exploration
Cost models count accesses at each level × energy per access, plus PE utilisation; search (exhaustive, random, learned) finds good mappings. Key effects: buffer capacity constraints, multicast/broadcast support in the network, and utilisation loss when layer shapes don't divide the array.

## In my work

The AIE array is spatial: kernels are placed on tiles and data moves through streams, memory tiles and neighbour memory. GEMM mappings on AIE-ML are typically output-stationary per tile (accumulate a C block in the tile) with broadcast of A/B tiles from memory tiles. Prompts:
- Why does output-stationary suit a tile with a large accumulator register file and limited local memory?
- How do memory-tile broadcast and cascade connections change which dataflows are cheap?

## Across the industry

| Design | Dataflow (main) | Spatial or temporal |
|---|---|---|
| Google TPU MXU | weight-stationary systolic | spatial (inside the MXU) |
| NVIDIA GPU | output-stationary per thread/warp tile | temporal |
| Eyeriss | row-stationary | spatial |
| AMD AIE / XDNA | mostly output-stationary per tile, compiler-chosen | spatial |
| Cerebras | weights resident on wafer, activations stream | spatial |

## Gotchas

- **Choosing a dataflow without layer shapes:** the best one depends on M, N, K, batch and kernel size.
- **Ignoring utilisation:** a 128×128 array running a 64-wide layer is half idle.
- **Counting FLOPs instead of accesses:** energy and speed come from data movement.

## Recall
- Q:: Which dataflow do TPU systolic arrays use? ;; A:: Weight-stationary.
- Q:: What is a PE? ;; A:: A processing element: one compute unit in an array.
- Q:: What did Eyeriss introduce? ;; A:: The row-stationary dataflow.
- Q:: Name a cost-model tool for mappings. ;; A:: Timeloop (or MAESTRO).
- Q:: Is the AIE array spatial or temporal? ;; A:: Spatial: kernels are placed on tiles and data streams between them.

## You can now…
- [ ] Name the main dataflows and what each keeps stationary.
- [ ] Explain spatial vs temporal architectures with examples.
- [ ] Map a small GEMM onto a PE array two ways and compare traffic.
- [ ] Explain why mapping search and cost models exist.

## References
- V. Sze, Y.-H. Chen, T.-J. Yang, J. Emer, *Efficient Processing of Deep Neural Networks*, Morgan & Claypool 2020.
- Y.-H. Chen et al., *Eyeriss: A Spatial Architecture for Energy-Efficient Dataflow for CNNs*, ISCA 2016.
- A. Parashar et al., *Timeloop: A Systematic Approach to DNN Accelerator Evaluation*, ISPASS 2019.
