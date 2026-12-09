---
title: "TPUs and systolic arrays"
tier: core
crash: 1w
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# TPUs and systolic arrays

> **Prereqs:** [dataflow taxonomy](02-dataflow-taxonomy.md), [scratchpads vs caches](07-scratchpads-vs-caches.md) · **Home of:** systolic arrays, TPU architecture · **Used by:** [IREE, XLA and TVM](../14-mlir-ml-compilers/12-iree-xla-tvm.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- A **systolic array** is a grid of multiply-accumulate cells where data pulses between neighbours each cycle; each value is reused across a row or column without returning to memory.
- Google's **TPU** builds each **TensorCore** around large **MXUs** (systolic matrix units, 128×128 in many generations), vector and scalar units, and software-managed **VMEM**.
- Careful with names: a **TPU TensorCore** is a whole core; an **NVIDIA Tensor Core** is a matrix unit inside an SM.
- The **XLA** compiler schedules everything statically: tiling, data movement and fusion.
- TPUs scale out with high-speed **ICI** links in 2D/3D tori to form pods.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *How does a systolic array get high reuse?* — Each weight loaded into a cell is used for every activation that flows through it, and partial sums flow to neighbours, so few values go back to memory.
2. *TPU TensorCore vs NVIDIA Tensor Core?* — A TPU TensorCore is a complete core with MXUs, vector units and memory; an NVIDIA Tensor Core is one matrix-multiply unit inside an SM.
3. *Why is the TPU compiler-driven?* — Hardware has simple control and software-managed memory, so XLA must plan tiling, data movement and fusion ahead of time.

</details>
<!-- p0:end -->

---

## Why it exists

Google built the TPU because neural-network inference was growing faster than CPU capacity could. Its core idea, the systolic array, gets very high matmul throughput per watt by passing data directly between neighbouring multiply-accumulate cells instead of through registers and caches. TPUs also show the extreme of compiler-driven design: the XLA compiler plans everything. Many NPUs borrow these ideas, and Google-track interviews expect you to know them.

## Mental model

A bucket brigade. Each person (cell) holds one value, receives a bucket from the left, adds their contribution, and passes it on, every tick in rhythm ("systolic", like a heartbeat). No one walks back to the well; each value is used by everyone it passes.

```
 Weight-stationary systolic array (weights W preloaded, one per cell)
   a3 a2 a1 →  [w00]→[w01]→[w02]     activations flow right
               ↓      ↓      ↓
   ...      →  [w10]→[w11]→[w12]     partial sums flow down
               ↓      ↓      ↓
            →  [w20]→[w21]→[w22]
               ↓      ↓      ↓
              c0     c1     c2        results leave at the bottom
```

**Where the analogy breaks:** inputs enter staggered (skewed) in time so the right values meet in the right cell, and arrays are large (e.g. 128×128), so filling and draining the pipeline takes many cycles.

## Core concepts

### 1. Systolic matrix multiply
Preload a block of weights into the cells; stream activation rows in from one side with a skew; each cell multiplies its weight by the passing activation and adds to the partial sum flowing through it. A 128×128 array performs 16,384 multiply-accumulates per cycle with only edge I/O.

### 2. TPU core organisation
A TPU chip has one or more **TensorCores** (note: a TPU TensorCore is a whole core, not NVIDIA's per-SM Tensor Core unit). Each has **MXUs** (systolic matrix units, 128×128 before v6e, 256×256 on v6e Trillium; all multiplies take bf16 and accumulate in FP32), a **vector unit** for elementwise ops and reductions, a scalar unit for control, and software-managed **VMEM**, fed from HBM. v4, v5p and v6e add SparseCores for embedding lookups (v5p has 4 per chip).

### 3. Compiler-driven execution
There's no hardware scheduling of the kind GPUs have. **XLA** fuses operations, tiles them to fit VMEM and MXU shapes, pads to multiples of 128, schedules DMA, and overlaps transfers with compute. Performance depends heavily on shapes compiling well (padding waste, layout choices).

### 4. Scale-out
Chips connect through **ICI** (inter-chip interconnect) links in 2D/3D tori to form pods; collectives run over ICI, and the compiler's sharding (GSPMD-style) partitions models across chips.

### Running example
A 4096³ BF16 GEMM on one MXU-based core: tiles of 128×128 weights are preloaded into the MXU, activations stream through, and XLA double-buffers weight tiles from VMEM; shapes not divisible by 128 get padded, wasting part of the array.

### 🔬 P2: Utilisation details
Array fill/drain overhead for small batches, utilisation loss from padding, the balance between MXU and vector-unit work (softmax and norms can become the bottleneck), and how sharding choices change per-chip shapes.

## In my work

Prompts:
- Both TPU and AIE rely on static, compiler-planned execution. What does each hardware give the compiler to work with, and which is harder to compile for?
- How would a weight-stationary systolic design and an AIE output-stationary mapping differ for decode (batch 1)?

## Across the industry

| | Google TPU | NVIDIA Tensor Core | AMD AIE-ML | Apple ANE / mobile NPUs |
|---|---|---|---|---|
| Matrix engine | large systolic MXU | small MMA unit per SM sub-partition | matrix unit per tile | proprietary arrays |
| Scheduling | XLA, static | warps, dynamic | compiler, static | vendor compiler |
| Memory near compute | VMEM | registers + shared memory | tile local + memory tiles | on-chip SRAM |

## Gotchas

- **Confusing TPU TensorCore with NVIDIA Tensor Core.**
- **Ignoring padding:** dimensions not multiples of the array size waste compute.
- **Assuming systolic arrays suit everything:** small batches and elementwise work use them poorly.

## Recall
- Q:: What is an MXU? ;; A:: The TPU's systolic matrix multiply unit.
- Q:: Typical MXU size? ;; A:: 128 × 128 before TPU v6e; 256 × 256 on v6e (Trillium).
- Q:: What compiler targets TPUs? ;; A:: XLA.
- Q:: What is ICI? ;; A:: The TPU inter-chip interconnect.
- Q:: Dataflow of a classic TPU systolic array? ;; A:: Weight-stationary.

## You can now…
- [ ] Explain how a systolic array computes a matmul and why it's efficient.
- [ ] Describe a TPU TensorCore's units and memory.
- [ ] Explain why TPUs depend on XLA and what the compiler does.
- [ ] Compare systolic MXUs with GPU tensor cores and AIE matrix units.

## References
- N. Jouppi et al., *In-Datacenter Performance Analysis of a Tensor Processing Unit*, ISCA 2017.
- N. Jouppi et al., *TPU v4: An Optically Reconfigurable Supercomputer for ML*, ISCA 2023.
- H. T. Kung, *Why Systolic Architectures?*, IEEE Computer 1982.
