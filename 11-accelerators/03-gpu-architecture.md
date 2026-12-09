---
title: "GPU architecture"
tier: core
crash: 72h
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# GPU architecture

> **Prereqs:** [ILP and VLIW](../02-computer-architecture/04-ilp-ooo-vliw.md), [memory hierarchy](../02-computer-architecture/06-memory-hierarchy.md), [SIMD](../02-computer-architecture/09-simd-and-vector.md) · **Home of:** GPU architecture · **Used by:** [CUDA basics](../12-parallel-programming/03-cuda-basics.md), [kernels](../15-kernels-hpc/README.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- A GPU is many **streaming multiprocessors (SMs)**. Each SM runs **warps** of 32 threads in lockstep (SIMT) and switches between warps every cycle to hide memory latency.
- Latency is hidden by **parallelism, not caches**: while some warps wait on memory, others compute. **Occupancy** = resident warps ÷ maximum warps per SM.
- Each SM has a large **register file**, software-managed **shared memory** (fast, banked) combined with L1, and **tensor cores** for matrix multiply-accumulate. All SMs share L2 and HBM.
- Threads in a warp that take different branches **diverge**: the paths run one after the other with lanes masked off.
- AMD equivalents: **CU** (compute unit), **wavefront** of 64 (32 on RDNA), **LDS** for shared memory, **MFMA** matrix instructions.

**Must-know numbers and formulas**
- H100 SXM: 132 SMs; per SM 64K 32-bit registers (256 KB) and up to 228 KB shared memory; max 64 warps (2048 threads) per SM (NVIDIA Hopper whitepaper).
- Warp = 32 threads (NVIDIA); wavefront = 64 (AMD CDNA).

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *How does a GPU hide memory latency?* — By keeping many warps resident and switching to a ready warp each cycle while others wait on memory. It needs enough independent work (occupancy and instruction-level parallelism).
2. *What is warp divergence and what does it cost?* — When lanes of one warp take different branches, the hardware runs each path in turn with inactive lanes masked, so throughput drops by up to the number of paths.
3. *Is higher occupancy always better?* — No. It helps hide latency, but using more registers or shared memory per thread (lower occupancy) can give more reuse and ILP and run faster. Measure.

</details>
<!-- p0:end -->

---

## Why it exists

GPUs dominate ML training and much of inference, and most kernel-engineering roles outside AMD expect you to reason about them. Their architecture is the opposite of a CPU's: instead of making one thread fast with caches and speculation, they keep thousands of threads in flight and switch between them to hide latency. Understanding that design explains occupancy, coalescing, bank conflicts and why tensor cores need specific data layouts.

## Mental model

A huge kitchen with many identical stations (SMs). Each station has several head chefs (warp schedulers), and each head chef directs a team of 32 cooks who all do the same step at the same time (a warp). When one team waits for an ingredient delivery, the head chef immediately switches to another team that's ready. More teams waiting at a station means the station is rarely idle.

```
 GPU
 ├── SM 0 … SM N-1  (e.g. 132 on H100 SXM)
 │     ├── 4 sub-partitions: warp scheduler + dispatch, register file slice,
 │     │                     FP32/INT cores, tensor core, load/store units
 │     ├── shared memory / L1 (configurable, up to ~228 KB shared on H100)
 │     └── resident warps (up to 64 per SM = 2048 threads)
 ├── L2 cache (shared by all SMs)
 └── HBM (≈3.35 TB/s on H100 SXM)         figures: H100 SXM
```

**Where the analogy breaks:** cooks in a team can take different branches, but then the team does each branch in turn with some cooks idle (divergence).

## Core concepts

### 1. SIMT execution
Kernels run as a grid of thread blocks; each block is assigned to one SM; its threads are grouped into **warps** of 32 that execute one instruction at a time for all active lanes. Each thread has its own registers and can branch; divergent branches are serialised with masks.

### 2. Latency hiding by occupancy
A memory load takes hundreds of cycles. Instead of caches and out-of-order execution, the SM keeps many warps resident and issues from whichever is ready. **Occupancy** = resident warps ÷ max warps; it's limited by registers per thread, shared memory per block, and block size. More occupancy hides more latency, but ILP within a warp (several independent loads) can achieve the same with fewer warps.

### 3. Memory hierarchy
Registers (largest, fastest storage on the chip: 256 KB per SM on H100) → shared memory (software-managed, banked, per block) and L1 → L2 (shared) → HBM. **Coalescing:** a warp's 32 accesses to consecutive addresses combine into a few wide transactions. **Bank conflicts:** shared memory has 32 banks; lanes hitting different addresses in the same bank serialise.

### 4. Tensor cores
Matrix units that compute small matrix multiply-accumulates (e.g. 16×8×16 tiles per instruction) on FP16/BF16/TF32/FP8/INT8 inputs with higher-precision accumulation. They supply most of the GPU's FLOPs: FP32 CUDA cores are an order of magnitude slower. Hopper adds warpgroup-level MMA (wgmma) and the **TMA** for asynchronous tile copies; Blackwell adds FP4/FP6 support, **Tensor Memory (TMEM)** for MMA accumulators and the `tcgen05` MMA instructions that can span a pair of SMs.

### 5. AMD GPU mapping
Compute unit (CU) ≈ SM; **wavefront** of 64 lanes on CDNA (32 on RDNA) ≈ warp; **LDS** ≈ shared memory; **MFMA** instructions ≈ tensor cores. Code that assumes 32-lane warps must be checked.

### Running example
The repo's GPU GEMM (4096³ BF16): ≈ 1.37 × 10¹¹ FLOPs, ≈ 0.14 ms at H100's ≈ 989 TFLOP/s dense BF16, AI ≈ 1365 FLOP/B, well above the ≈ 300 ridge, so compute-bound: the kernel must keep tensor cores fed via shared-memory tiles and async copies.

### 🔬 P2: Hopper and Blackwell features
Thread-block **clusters** with distributed shared memory, TMA multicast, **warp specialisation** (producer/consumer warps with mbarriers), wgmma operating on shared-memory operands, and new low-precision formats. These change the best kernel structure from "every warp does everything" to pipelined roles.

## In my work

Prompts:
- Explain AIE to a GPU engineer: which AIE concept maps to SM, warp, shared memory and tensor core, and where the analogy fails (no warp switching, compile-time placement)?
- Why does an NPU not need occupancy to hide latency?

## Across the industry

| | NVIDIA (Hopper) | AMD (CDNA 3) | Intel (Xe / Gaudi) | Apple GPU |
|---|---|---|---|---|
| Core unit | SM | CU | Xe core / TPC (Gaudi) | GPU core |
| SIMD width | warp 32 | wavefront 64 | varies | 32 |
| Matrix unit | tensor core | matrix core (MFMA) | XMX / MME | (via ANE/AMX for ML) |
| Shared memory | shared memory | LDS | SLM | threadgroup memory |

## Gotchas

- **Equating occupancy with performance.**
- **Assuming FP32 CUDA-core FLOPs** when quoting peak; ML peaks are tensor-core numbers.
- **Warp-size assumptions** when porting to AMD.
- **Quoting datasheet peaks with sparsity** as if they were dense.

## Recall
- Q:: What is an SM? ;; A:: A streaming multiprocessor: the GPU's core, with warp schedulers, register file, shared memory/L1, and CUDA and tensor cores.
- Q:: What is SIMT? ;; A:: Single instruction, multiple threads: one instruction stream drives a warp of threads, each with its own registers and the ability to diverge.
- Q:: Define occupancy. ;; A:: Active warps per SM ÷ the maximum warps an SM supports; limited by registers, shared memory and block size.
- Q:: What do tensor cores do? ;; A:: Matrix multiply-accumulate on small tiles (e.g. FP16/BF16/FP8 inputs with FP32 accumulation) at much higher throughput than scalar cores.
- Q:: AMD names for SM, warp and shared memory? ;; A:: Compute unit (CU), wavefront, local data share (LDS).
- Q:: Where does a GPU's L2 sit? ;; A:: Shared by all SMs, between the SMs and HBM.

## You can now…
- [ ] Explain SIMT execution, warps and divergence.
- [ ] Explain how GPUs hide latency and what limits occupancy.
- [ ] Describe the GPU memory hierarchy, coalescing and bank conflicts.
- [ ] Explain tensor cores and map NVIDIA terms to AMD terms.

## References
- NVIDIA H100 Tensor Core GPU Architecture whitepaper.
- NVIDIA CUDA C++ Programming Guide (hardware implementation chapter).
- AMD CDNA 3 Instruction Set Architecture / MI300 whitepaper.
