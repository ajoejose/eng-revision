---
title: "GEMM from naive to peak (capstone)"
tier: core
crash: 72h
roles: [kernel]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# GEMM from naive to peak (capstone)

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** every earlier technique applied to one GEMM, with numbers at each step; CPU, GPU and AIE views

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
- Q:: Order of the GEMM optimisation ladder? ;; A:: Loop order, cache tiling, register micro-kernel, vectorisation or matrix units, packing, parallelisation, overlapped data movement.
- Q:: What does packing do in BLAS-style GEMM? ;; A:: Copies A and B panels into contiguous buffers in the exact order the micro-kernel reads them.
- Q:: How does tiling change GEMM's arithmetic intensity (FP32, tile T)? ;; A:: From about 0.25 to about T/4 FLOP per byte.
- Q:: What is a micro-kernel's job? ;; A:: Compute a small block of C held in registers with outer-product FMAs from packed A and B.
- Q:: GPU equivalent of cache tiling and register tiling? ;; A:: Block tiles staged in shared memory, and per-thread (or per-warp) fragments held in registers feeding tensor cores.
- Q:: How do you know you're done optimising? ;; A:: When achieved FLOP/s is close to the compute roof (e.g. 80–90% of a vendor library) or further gains aren't worth the complexity.

## You can now…
- [ ] TODO

## References
TODO
