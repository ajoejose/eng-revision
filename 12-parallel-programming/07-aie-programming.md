---
title: "Programming the AI Engine"
tier: core
crash: 1w
roles: [kernel, compiler]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Programming the AI Engine

> **Prereqs:** [AIE architecture](../11-accelerators/04-aie-architecture.md), [data movement](../15-kernels-hpc/04-data-movement.md), [ILP and VLIW](../02-computer-architecture/04-ilp-ooo-vliw.md) · **Home of:** programming the AI Engine · **Used by:** [MLIR-AIE, IRON and AIR](../14-mlir-ml-compilers/09-mlir-aie-iron-air.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- An AIE program has two parts: **kernels** (C++ functions running on one tile's VLIW core, using the AIE API or intrinsics for vectors) and a **graph** that places kernels and connects them with buffers or streams.
- Kernels work on **windows/buffers** in local memory or **streams**; vector types like `aie::vector<int8, 64>` and `aie::mmul` map to the vector and matrix units.
- Data movement is explicit: DMAs with **buffer descriptors**, locks for producer/consumer handshakes, and memory tiles for staging.
- **IRON** (public, Python on mlir-aie) expresses the same: workers on tiles, **ObjectFIFOs** between them, and runtime sequences for host data transfers.
- Performance comes from keeping the VLIW slots full (pipelined inner loops, no stalls) and overlapping DMA with compute.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *What's the difference between an AIE kernel and an AIE graph?* — The kernel is the code on one core; the graph describes placement and the data connections (buffers, streams, DMAs) between kernels and the outside world.
2. *How do you know an AIE kernel is efficient?* — Check that the inner loop is software-pipelined with a low initiation interval and that vector or matrix units are busy every cycle (compiler reports, assembly, profiling).
3. *What does an ObjectFIFO give an IRON program?* — Synchronised, multi-buffered data transfer between producer and consumer tiles without writing locks and DMA descriptors by hand.

</details>
<!-- p0:end -->

---

## Why it exists

The AI Engine's performance comes from static mapping, explicit data movement and VLIW cores, so programming it means writing two things: efficient per-core kernels and a correct, well-fed dataflow design around them. This page covers both, using public tools (the AIE API, Vitis-style graphs, and the open mlir-aie/IRON flow), as the contrast to CUDA and Triton.

## Mental model

Designing a factory floor and training each worker. The floor plan (graph) says which station does what and how materials flow between stations; the training (kernel code) makes each worker fast at their task. A great worker in a badly planned floor waits for materials; a perfect floor plan with slow workers wastes the flow.

```
 IRON-style design (conceptual)
   host DDR ──shim DMA──► ObjectFIFO "inA" ──► memory tile ──► ObjectFIFO ──► Worker(core 0,2): kernel()
   host DDR ──shim DMA──► ObjectFIFO "inB" ──────────────────────────────────┘        │
   host DDR ◄─shim DMA── ObjectFIFO "out" ◄──────────────────────────────────────────┘
   runtime sequence: fill inA/inB from host buffers, drain out
```

**Where the analogy breaks:** the floor plan is compiled into hardware configuration (routes, DMA programs, locks) before anything runs; you can't rearrange it at runtime.

## Core concepts

### 1. Kernels
C++ functions compiled for one tile's VLIW core. They use vector types and operations from the **AIE API** (e.g. `aie::vector`, `aie::load_v`, `aie::mmul` for matrix multiply blocks, accumulators with explicit precision) or lower-level intrinsics. Inputs and outputs are buffers in local memory (or streams). Performance depends on keeping the inner loop software-pipelined with a low initiation interval (II).

### 2. The design around kernels
- **Placement:** which tile runs which kernel.
- **Data movement:** ObjectFIFOs (IRON/mlir-aie) or buffers and streams (graph-based flows) connecting kernels, memory tiles and shim DMAs.
- **Synchronisation:** generated from ObjectFIFO acquire/release (locks underneath).
- **Runtime sequence:** host-side description of which DDR buffers to transfer, in what shapes, to drive the design.

### 3. ObjectFIFO usage pattern
Producer: `acquire` an element for writing, fill it, `release`. Consumer: `acquire` for reading, use it, `release`. Depth 2 gives ping-pong; the compiler generates buffers, locks and DMA descriptors, including multi-dimensional access patterns for reshaping.

### 4. Kernel performance checklist
Vectorise fully (use the widest supported operations); keep accumulators in registers across the K loop; make loops countable and unrollable (`chess_prepare_for_pipelining`-style pragmas in vendor tools, or compiler hints); avoid scalar work in the inner loop; check the generated schedule and II.

### 5. Design performance checklist
Enough columns/tiles to use the array; input bandwidth from shim DMAs sufficient for the compute (roofline at the array level); memory-tile broadcast to avoid duplicate DDR reads; double buffering everywhere; minimal host round trips.

### Running example: int8 GEMM on a column of tiles
Each compute tile computes a 64×64 int32 C block from 64×64 int8 A and B tiles (budget: A 4 KB + B 4 KB + C 16 KB = 24 KB, double-buffered 48 KB, which fits the 64 KB AIE-ML local memory with room for the stack), K-loop over tiles delivered via ObjectFIFOs from a memory tile that broadcasts A across the column; results stream back through the memory tile to the shim.

### 🔬 P2: Deeper topics
Packet-switched flows to share routes, cascade-based K-splitting, multi-dimensional DMA access patterns for on-the-fly transposes, trace instrumentation, and runtime reconfiguration between layers.

## In my work

This is your daily work; turn it into public-safe material. Prompts:
- Write a minimal IRON design (from the public examples) for a passthrough and for a vector scale, and explain each part.
- Describe how you diagnose a kernel stuck at a high II versus a design starved by DMA.

## Across the industry

| | AIE (IRON / mlir-aie) | CUDA | Triton | TPU Pallas |
|---|---|---|---|---|
| Per-core code | C++ kernels with AIE API | `__global__` functions | Python block programs | Python kernels with VMEM refs |
| Data movement | ObjectFIFOs → DMA + locks | loads, cp.async, TMA | implicit | explicit copies, compiler pipelining |
| Mapping | static placement | dynamic block scheduling | dynamic | compiler grid |
| Open toolchain | mlir-aie, Peano | partly (PTX docs) | yes | yes (JAX) |

## Gotchas

- **Local memory overflow** once double buffering and stacks are counted.
- **Lock or ObjectFIFO depth mismatches** cause hangs.
- **Scalar code in inner loops** destroys the VLIW schedule.
- **Optimising the kernel while the design is DMA-starved** (check both).

## Recall
- Q:: What language are AIE kernels written in? ;; A:: C++ with the AIE API or intrinsics.
- Q:: What synchronises AIE buffers? ;; A:: Locks.
- Q:: Where do host transfers get described in IRON? ;; A:: In the runtime sequence.
- Q:: Which compiler builds kernels in the open flow? ;; A:: Peano (llvm-aie).
- Q:: Key performance metric for an AIE inner loop? ;; A:: Its initiation interval (II).

## You can now…
- [ ] Explain the two halves of AIE programming: kernels and the design around them.
- [ ] Use the ObjectFIFO acquire/release pattern correctly.
- [ ] List the kernel-level and design-level performance checks.
- [ ] Compare AIE programming with CUDA, Triton and Pallas.

## References
- github.com/Xilinx/mlir-aie: programming guide and IRON examples.
- AMD AIE API User Guide (Vitis documentation).
- AMD AM020, *AIE-ML Architecture Manual*.
