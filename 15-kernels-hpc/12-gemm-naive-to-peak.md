---
title: "GEMM from naive to peak (capstone)"
tier: core
crash: 72h
roles: [kernel]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# GEMM from naive to peak (capstone)

> **Prereqs:** every earlier page in this section, [roofline](../02-computer-architecture/10-performance-models.md) · **Home of:** the GEMM capstone · **Lab:** [labs/gemm](../labs/gemm/README.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- One GEMM, every technique: **loop order → cache tiling → register micro-kernel → vectorisation / matrix units → packing → parallelism → overlapped data movement.**
- Each step targets one bottleneck; measure GFLOP/s after each and compare with the roofline bound.
- Cache tiling raises arithmetic intensity from ≈0.25 to ≈T/4 FLOP/B (FP32), moving the kernel from the memory slope to the compute roof.
- The **micro-kernel** keeps a block of C in registers and does outer-product updates, so each loaded A and B value feeds many FMAs.
- On GPUs the same ladder appears as global → shared → register tiling plus tensor cores and async copies; on AIE as DDR → memory tile → local memory tiling with DMA ping-pong.

**Must-know numbers and formulas**
- FLOPs = 2·M·N·K; 1024³ = 2.15 GFLOP.
- Lab result at N = 1024 (cloud build machine): naive 0.25 GFLOP/s → tiled (T = 64) 19.8 GFLOP/s, 78× faster for the same FLOPs.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Walk me through optimising GEMM.* — Baseline and roofline → fix loop order for unit stride → cache-block for L2/L1 → register micro-kernel (e.g. 6×16 C block) → SIMD or tensor units → pack A and B panels → parallelise over cores/SMs → overlap loads with compute. Measure at each step against peak.
2. *Why does a register micro-kernel help after cache tiling?* — Cache tiling cuts DRAM traffic, but loads from L1 still cost instructions and bandwidth. Holding a C block in registers reuses each loaded A and B element across many FMAs, so FMA units, not loads, become the limit.
3. *Why did the naive 1024 GEMM run at only 0.25 GFLOP/s?* — Walking B by column with a 4 KB power-of-two stride maps the accesses to the same few cache sets, so nearly every load misses: conflict misses on top of having no reuse.

</details>
<!-- p0:end -->

---

## Why it exists

GEMM is the core of deep learning and the classic test of whether someone understands hardware. Taking one GEMM from a naive loop to near peak uses every technique in this section in order, and each step has a measurable reason. It's also the most common live-coding and discussion topic in kernel interviews.

## Mental model

Climbing a ladder where each rung removes the current bottleneck: first memory traffic, then load-instruction overhead, then latency, then idle cores. Each rung only helps once the rung below is in place.

```
 GFLOP/s (log)
   peak ─────────────────────────────────────────────── compute roof
        │                                  ┌── 7. overlap data movement
        │                             ┌────┘   6. parallelise (cores/SMs)
        │                        ┌────┘        5. pack panels
        │                   ┌────┘             4. SIMD / matrix units
        │              ┌────┘                  3. register micro-kernel
        │         ┌────┘                       2. cache tiling
        │    ┌────┘                            1. loop order (unit stride)
  naive ●────┘
```

**Where the analogy breaks:** the order isn't fixed; on GPUs, parallelism comes first by construction, and on AIE, data movement is designed in from the start.

## Core concepts

### The ladder on a CPU (repo canonical size: N = 1024, FP32)
1. **Baseline and roofline.** 2.15 GFLOP, ideal AI ≈ 171 FLOP/B → target the compute roof. The lab's naive i-j-k loop measured **0.25 GFLOP/s**: B is walked by column with a 4 KB stride, so almost every load misses (conflict misses on top of no reuse).
2. **Loop order (i-k-j).** The inner loop walks B and C by rows at unit stride; typically an order of magnitude faster.
3. **Cache tiling.** Blocks of A, B and C that fit L2/L1 raise reuse (AI ≈ T/4). The lab's tiled version (T = 64) measured **19.8 GFLOP/s, 78× the naive loop**.
4. **Register micro-kernel.** Hold an mr × nr block of C in registers, outer-product updates ([page 03](03-vectorization-and-registers.md)).
5. **SIMD / matrix units.** FMAs on full vectors; AMX or SME where available.
6. **Packing.** Copy A and B panels into micro-kernel order ([page 04](04-data-movement.md)).
7. **Parallelise** over cores (split M and N blocks), keeping each core's working set in its own caches.
8. **Overlap** packing and prefetch with compute.
Well-tuned BLAS reaches 80–95% of the core's FMA peak.

### The same ladder on a GPU (canonical size: 4096³, BF16)
Block tiles in shared memory → warp tiles → thread/fragment tiles in registers → tensor-core MMA → multi-stage async copies (cp.async / TMA) → swizzled shared memory to avoid bank conflicts → tile rasterisation for L2 reuse → split-K or Stream-K for skinny shapes. Good kernels reach 70–90% of tensor-core peak; vendor libraries more.

### The same ladder on AIE-ML
DDR → memory tile (shim DMA, reshape and broadcast) → compute tile local memory (double-buffered via BD chains and locks) → int8/bf16 matrix micro-kernel with accumulators → cascade or memory-tile reduction across tiles → a placement that keeps every column's DMA bandwidth busy. The roofline question is the same: is the array fed fast enough from DDR, and is each core's inner loop at its target II?

### What to say at each step in an interview
For each rung: what was the bottleneck, what you changed, how you measured it, and what moved next. Numbers make it credible: "tiling took us from 0.25 to 19.8 GFLOP/s; the next limit was load instructions, so we added a register block".

### 🔬 P2: Beyond the ladder
- **Epilogue fusion** (bias, activation, quantisation) into the GEMM.
- **Batched and grouped GEMM** (MoE experts), and **Stream-K** load balancing.
- **Precision ladder:** FP32 → TF32 → BF16 → FP8 → FP4, with accumulation choices.

## In my work

Prompts:
- Write the AIE-ML version of this ladder for one specific shape, with numbers for each level's tile size and the DMA bandwidth needed.
- Which rung was hardest in practice on AIE, and why is it different from a GPU?

## Across the industry

| | CPU | NVIDIA GPU | TPU | AIE-ML |
|---|---|---|---|---|
| Reference implementation | BLIS, OpenBLAS, MKL, oneDNN | cuBLAS, CUTLASS, Triton | XLA | vendor kernels, mlir-aie examples |
| Inner engine | FMA SIMD / AMX | tensor cores | MXU | matrix unit |
| Hardest rung | register blocking + packing | async pipelines + bank conflicts | compiler handles most | data movement + placement |

## Gotchas

- **Measuring at sizes that fit in cache** overstates performance.
- **Power-of-two leading dimensions** cause cache-set conflicts; pad.
- **Skipping correctness checks** after each rung; tiling bugs show up only at edges.
- **Comparing against naive only:** always report the fraction of peak and of a library.

## Recall
- Q:: Order of the GEMM optimisation ladder? ;; A:: Loop order, cache tiling, register micro-kernel, vectorisation or matrix units, packing, parallelisation, overlapped data movement.
- Q:: What does packing do in BLAS-style GEMM? ;; A:: Copies A and B panels into contiguous buffers in the exact order the micro-kernel reads them.
- Q:: How does tiling change GEMM's arithmetic intensity (FP32, tile T)? ;; A:: From about 0.25 to about T/4 FLOP per byte.
- Q:: What is a micro-kernel's job? ;; A:: Compute a small block of C held in registers with outer-product FMAs from packed A and B.
- Q:: GPU equivalent of cache tiling and register tiling? ;; A:: Block tiles staged in shared memory, and per-thread (or per-warp) fragments held in registers feeding tensor cores.
- Q:: How do you know you're done optimising? ;; A:: When achieved FLOP/s is close to the compute roof (e.g. 80–90% of a vendor library) or further gains aren't worth the complexity.

## You can now…
- [ ] Walk through the GEMM ladder from naive to peak, naming the bottleneck each rung removes.
- [ ] Quote the lab's measured numbers and explain the 78× gap.
- [ ] Describe the GPU and AIE-ML versions of the ladder.
- [ ] Present a GEMM optimisation story with numbers in an interview.

## References
- K. Goto, R. van de Geijn, *Anatomy of High-Performance Matrix Multiplication*, 2008.
- S. Boehm, *How to Optimize a CUDA Matmul Kernel for cuBLAS-like Performance* (blog).
- NVIDIA CUTLASS documentation; Triton matmul tutorial; Xilinx/mlir-aie programming examples (matrix multiply).
