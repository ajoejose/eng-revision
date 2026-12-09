---
title: "Runbook: triaging a slow kernel"
tier: brief
crash: 4w
roles: [kernel]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Runbook: triaging a slow kernel

> **Prereqs:** [optimisation method](../15-kernels-hpc/01-optimization-method.md), [performance models](../02-computer-architecture/10-performance-models.md) · **Home of:** slow-kernel runbook · **Used by:** [performance regression](03-performance-regression.md)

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
"This kernel is slow" has many possible causes. A fixed order (measure → model → profile → fix → verify) stops you tuning the wrong thing, and gives an answer interviewers expect in design and debugging rounds.

## Mental model
Locate the kernel on the roofline: how far below the roof, and which roof?
```
achieved FLOP/s ┃            ___________ compute roof
                ┃          /
                ┃        /  ● B (near memory roof → reduce bytes)
                ┃      /
                ┃    /    ● C (far below both → latency/parallelism/overhead)
                ┗━━━━━━━━━━━━━━━━━━━━━ arithmetic intensity
```

## Core concepts
**1. Measure.** Warm-up, device sync, median of many runs, fixed clocks; confirm it's actually slow vs a baseline or the expected number.

**2. Model.** FLOPs and minimum bytes → AI → roofline bound → expected time. Example: 4096³ BF16 GEMM on H100: 137 GFLOP ÷ 989 TFLOP/s ≈ 0.14 ms at peak; if it takes 0.5 ms, you're at ~28% of peak.

**3. Profile.**
| Platform | Tool | Look at |
|---|---|---|
| NVIDIA | Nsight Compute | SOL %, achieved occupancy, warp stall reasons, L2/DRAM throughput, bank conflicts |
| AMD | rocprof / Omniperf | VALU/MFMA utilisation, LDS bank conflicts, HBM bandwidth |
| CPU | perf, VTune | IPC, cache misses, vectorisation, top-down breakdown |
| AIE | event traces | core active vs stalled, lock waits, DMA activity, kernel loop II |

**4. Fix the biggest gap.**
- *Memory-bound*: more reuse (bigger tiles), fusion, smaller dtypes, coalesced/vectorised access.
- *Compute-bound*: use matrix units, cut non-MAC instructions, unroll, better instruction scheduling/II.
- *Below both*: not enough parallelism (occupancy, too few blocks/cores), latency not hidden (add pipelining/double buffering), launch or sync overhead (fuse kernels, CUDA graphs, batch work).

**5. Verify.** Check correctness, record before/after numbers and the reason.

## In my work
On AIE the usual finding is "core stalled on lock acquire": the core waits for DMA, so the kernel is data-movement-bound even though the math is fast. The fixes are deeper ObjectFIFOs (double/triple buffering), larger tiles to raise reuse, using memory tiles to broadcast shared operands, or rebalancing columns so DMA channels aren't oversubscribed.

## Across the industry
The same runbook is used at every kernel team; only the profilers differ. Interviewers often give a scenario ("GEMM at 30% of peak, what do you check?") and expect this order.

## Gotchas
- Optimising before modelling: you don't know what "fast" is.
- Profiler overhead and replay can change timing; use it for ratios, not absolute times.
- A kernel can be fast and the end-to-end slow because of launches, syncs or host copies; check the timeline first.

## Recall
- Q:: Steps in order? ;; A:: Measure, model, profile, fix, verify.
- Q:: Fix for a compute-bound kernel? ;; A:: Use vector or matrix units better and reduce non-math instructions.
- Q:: Fix for a memory-bound kernel? ;; A:: Reduce bytes moved.
- Q:: Below both roofs means? ;; A:: Latency, parallelism or overhead problems.
- Q:: Where to look on AIE? ;; A:: Event traces for DMA and lock stalls and the kernel's loop II.

## You can now…
- [ ] Place a kernel on the roofline from FLOPs, bytes and time
- [ ] Map each roofline position to a class of fixes
- [ ] Name the profiler and key metrics for GPU, CPU and AIE

## References
- NVIDIA Nsight Compute documentation
- AMD Omniperf / ROCm Compute Profiler documentation
- AMD mlir-aie documentation: tracing
- Williams et al., Roofline (CACM 2009)
