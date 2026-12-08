---
title: "Vectorisation and register blocking"
tier: core
crash: 1w
roles: [kernel]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Vectorisation and register blocking

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** micro-kernels, register pressure vs occupancy, intrinsics

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- The inner **micro-kernel** holds a block of C in registers and does outer-product updates from vectors of A and B.
- Size the register block so all accumulators plus A/B operands fit the register file (e.g. 16 AVX-512 zmm registers for C plus a few for inputs).
- Enough independent accumulators hide FMA latency: latency × units = accumulators needed.
- On GPUs, the trade-off is registers per thread vs **occupancy**; spills to local memory are expensive.
- Use intrinsics or matrix APIs (WMMA/MMA, AIE `aie::mmul`) when the compiler won't produce the best code.

**Must-know numbers and formulas**
- Accumulators needed ≈ FMA latency × FMA units (e.g. 4 cycles × 2 units = 8 vector accumulators).

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Why a 6×16 (or similar) register block for AVX2 GEMM?* — It fills most of the 16 ymm registers with C accumulators while leaving room for A broadcasts and B loads, and gives enough independent FMAs to hide latency.
2. *How do you hide FMA latency?* — Keep at least latency × number of FMA units independent accumulators in flight.
3. *Registers vs occupancy on GPUs?* — More registers per thread enable bigger register tiles and more reuse but fewer resident warps; tune for the best throughput, not maximum occupancy.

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
- Q:: What does a micro-kernel keep in registers? ;; A:: A block of the output C.
- Q:: Symptom of register spills on GPUs? ;; A:: Local memory traffic in the profiler.
- Q:: AVX-512 vector registers count? ;; A:: 32 zmm registers.
- Q:: What is an outer-product update? ;; A:: C_block += a_column × b_row for one k step.
- Q:: AIE API type for matrix multiply blocks? ;; A:: aie::mmul.

## You can now…
- [ ] TODO

## References
TODO
