---
title: "GPU architecture"
tier: core
crash: 72h
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# GPU architecture

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** SMs, warps, SIMT, register file, shared memory, tensor cores, occupancy; AMD CUs, wave64, LDS, MFMA

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- A GPU is many **streaming multiprocessors (SMs)**. Each SM runs **warps** of 32 threads in lockstep (SIMT) and switches between warps every cycle to hide memory latency.
- Latency is hidden by **parallelism, not caches**: while some warps wait on memory, others compute. **Occupancy** = resident warps ÷ maximum warps per SM.
- Each SM has a large **register file**, software-managed **shared memory** (fast, banked) combined with L1, and **tensor cores** for matrix multiply-accumulate. All SMs share L2 and HBM.
- Threads in a warp that take different branches **diverge**: the paths run one after the other with lanes masked off.
- AMD equivalents: **CU** (compute unit), **wavefront** of 64 (32 on RDNA), **LDS** for shared memory, **MFMA** matrix instructions.

**Must-know numbers and formulas**
- H100 SXM: 132 SMs; per SM 64K 32-bit registers (256 KB) and up to 228 KB shared memory; max 64 warps (2048 threads) per SM *(verify)*.
- Warp = 32 threads (NVIDIA); wavefront = 64 (AMD CDNA).

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *How does a GPU hide memory latency?* — By keeping many warps resident and switching to a ready warp each cycle while others wait on memory. It needs enough independent work (occupancy and instruction-level parallelism).
2. *What is warp divergence and what does it cost?* — When lanes of one warp take different branches, the hardware runs each path in turn with inactive lanes masked, so throughput drops by up to the number of paths.
3. *Is higher occupancy always better?* — No. It helps hide latency, but using more registers or shared memory per thread (lower occupancy) can give more reuse and ILP and run faster. Measure.

</details>
<!-- p0:end -->

---

## Why it exists
TODO

## Mental model
TODO (one analogy + one diagram + where the analogy breaks)

## Core concepts
TODO

## In my work
TODO (public sources only. Prompts: why does XDNA do it this way? what breaks if…? why does NVIDIA differ?)

## Across the industry
TODO (one comparison table)

## Gotchas
TODO

## Recall
- Q:: What is an SM? ;; A:: A streaming multiprocessor: the GPU's core, with warp schedulers, register file, shared memory/L1, and CUDA and tensor cores.
- Q:: What is SIMT? ;; A:: Single instruction, multiple threads: one instruction stream drives a warp of threads, each with its own registers and the ability to diverge.
- Q:: Define occupancy. ;; A:: Active warps per SM ÷ the maximum warps an SM supports; limited by registers, shared memory and block size.
- Q:: What do tensor cores do? ;; A:: Matrix multiply-accumulate on small tiles (e.g. FP16/BF16/FP8 inputs with FP32 accumulation) at much higher throughput than scalar cores.
- Q:: AMD names for SM, warp and shared memory? ;; A:: Compute unit (CU), wavefront, local data share (LDS).
- Q:: Where does a GPU's L2 sit? ;; A:: Shared by all SMs, between the SMs and HBM.

## You can now…
- [ ] TODO

## References
TODO
