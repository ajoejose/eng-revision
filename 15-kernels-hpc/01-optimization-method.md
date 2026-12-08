---
title: "The optimisation method"
tier: core
crash: 72h
roles: [kernel]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# The optimisation method

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** measure → roofline → find the bottleneck → fix → verify

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Follow a loop: **measure → model → find the bottleneck → change one thing → verify correctness → measure again.**
- Start with a **correct, tested baseline** and a reference (NumPy, a vendor library) to check results and compare speed.
- **Model first**: compute FLOPs, bytes and arithmetic intensity, and place the kernel on the roofline to know the ceiling and which resource limits it.
- **Profile** to confirm: achieved bandwidth and FLOP/s, occupancy, stall reasons, cache hit rates, bank conflicts (Nsight Compute, perf, AIE traces).
- Report results as **% of the relevant roof**, with warm-up, several runs and the variance; stop when the remaining gain isn't worth the complexity.

**Must-know numbers and formulas**
- Attainable = min(peak, AI × bandwidth). Efficiency = achieved ÷ attainable.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Your kernel is at 30% of peak. Walk me through what you do.* — Compute AI and the roofline bound. If it's memory-bound and already near the bandwidth line, raise AI (tiling, fusion, lower precision). If it's below both roofs, profile: parallelism and occupancy, coalescing, bank conflicts, stalls, launch overhead. Fix one, re-measure.
2. *How do you benchmark a kernel properly?* — Warm up, synchronise around the timed region, repeat and take the median or min, fix clocks if possible, check variance, and compare against a strong baseline.
3. *How do you avoid optimising the wrong thing?* — Profile the whole workload first: optimise the kernels that dominate time (Amdahl), and confirm each change with numbers.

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
- Q:: First step before optimising a kernel? ;; A:: A correct, tested baseline plus a reference implementation to compare results and speed.
- Q:: What tells you whether a kernel is compute- or memory-bound? ;; A:: Its arithmetic intensity relative to the machine's ridge point (roofline), confirmed by profiling.
- Q:: Three things to raise arithmetic intensity? ;; A:: Tiling for reuse, fusing kernels to keep intermediates on-chip, using narrower data types.
- Q:: Why change one thing at a time? ;; A:: So each speed-up (or slowdown) can be attributed to a cause.
- Q:: How should you report a speed-up? ;; A:: As achieved FLOP/s or bandwidth vs the roofline bound and vs a baseline, with run count and variance.

## You can now…
- [ ] TODO

## References
TODO
