---
title: "Runbook: triaging a slow kernel"
tier: brief
crash: 4w
roles: [kernel]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Runbook: triaging a slow kernel

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** roofline position, counters, traces

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- 1. **Measure** properly (warm-up, sync, medians) and confirm the slowdown.
- 2. **Model**: FLOPs, bytes, arithmetic intensity, roofline bound: how far off are you and which roof applies?
- 3. **Profile**: achieved bandwidth and FLOP/s, occupancy, stall reasons, cache hit rates, bank conflicts, DMA waits (AIE traces).
- 4. **Fix the biggest gap**: reuse/tiling (memory-bound), vectorisation/matrix units (compute-bound), parallelism and latency hiding (below both roofs).
- 5. **Verify** correctness and record the numbers.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Profiler shows low occupancy and memory stalls. What do you try?* — Increase parallelism or loads in flight (more warps or ILP, async copies, double buffering), reduce registers or shared memory per block if they limit occupancy, and improve coalescing.
2. *Kernel is at the bandwidth roof but slow. Now what?* — It's memory-bound and efficient; reduce bytes with fusion, better reuse or lower precision.
3. *How do you know when to stop?* — When near the relevant roof or a strong library baseline, or further gains don't justify the complexity.

</details>
<!-- p0:end -->

---

<!-- brief page: keep the 2-minute box plus short, complete basics. Drop sections that don't apply. -->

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
- Q:: Steps in order? ;; A:: Measure, model, profile, fix, verify.
- Q:: Fix for a compute-bound kernel? ;; A:: Use vector or matrix units better and reduce non-math instructions.
- Q:: Fix for a memory-bound kernel? ;; A:: Reduce bytes moved.
- Q:: Below both roofs means? ;; A:: Latency, parallelism or overhead problems.
- Q:: Where to look on AIE? ;; A:: Event traces for DMA and lock stalls and the kernel's loop II.

## You can now…
- [ ] TODO

## References
TODO
