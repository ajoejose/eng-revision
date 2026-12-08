---
title: "The optimisation method"
tier: core
crash: 72h
roles: [kernel]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# The optimisation method

> **Prereqs:** [Performance models and the roofline](../02-computer-architecture/10-performance-models.md), [perf and profiling](../09-debugging-profiling/04-perf-and-profiling.md) · **Home of:** the kernel optimisation method · **Used by:** every page in this section, [runbook: slow kernel](../16-production-engineering/07-runbook-slow-kernel.md)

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

Kernel optimisation is easy to do badly: you try tricks you've read about, one makes things faster by accident, another slower, and you can't say why. A repeatable method turns it into engineering. You know the ceiling before you start, you know which resource is the limit, and every change is measured and explained. Interviewers probe this directly ("your kernel is at 30% of peak, what do you do?"), because it shows whether you understand hardware or only recipes.

## Mental model

A doctor's diagnosis: take vitals (measure), compare them with what's normal for this patient (the roofline bound), order the right test (profile the suspected resource), treat one thing, then check the patient again. Treating symptoms at random is how you get speed-ups you can't explain and regressions you can't find.

```
   ┌──────────┐   ┌──────────────┐   ┌──────────────┐   ┌──────────────┐   ┌──────────┐
   │ Baseline │ → │ Model: FLOPs,│ → │ Profile: what│ → │ Change ONE   │ → │ Verify:  │
   │ + tests  │   │ bytes, AI,   │   │ limits it?   │   │ thing        │   │ correct? │
   │          │   │ roofline     │   │              │   │              │   │ faster?  │
   └──────────┘   └──────────────┘   └──────────────┘   └──────────────┘   └────┬─────┘
        ▲                                                                       │
        └────────────────────────── repeat until close to the roof ─────────────┘
```

**Where the analogy breaks:** patients don't change between visits, but kernels do. A fix can move the bottleneck to a different resource, so you re-model after every big change rather than following one diagnosis to the end.

## Core concepts

### 1. Start with a correct baseline and a reference
Write the simplest correct kernel, plus a trusted reference (NumPy, PyTorch, a vendor library) to check results ([numerical validation](../16-production-engineering/02-numerical-validation.md)) and to compare speed. Every later step must keep matching the reference within tolerance.

### 2. Model before you measure deeply
Count FLOPs and the minimum bytes the kernel must move, compute arithmetic intensity (AI), and place it on the [roofline](../02-computer-architecture/10-performance-models.md). This gives two answers at once: the best time the hardware allows, and whether the target is compute or memory. Running example (the repo's CPU GEMM, N = 1024 FP32): 2.15 GFLOP, ≈12.6 MB minimum traffic, AI ≈ 171 FLOP/B, which is far above a typical CPU ridge, so the goal is the compute roof.

### 3. Measure properly
- Warm up (first runs pay for page faults, JIT, cold caches).
- Synchronise around the timed region on accelerators (kernel launches are asynchronous).
- Repeat and report the median (or min for "best achievable"), with spread.
- Fix what you can: CPU pinning, GPU clocks, no other load.
- Report **efficiency**: achieved FLOP/s ÷ the applicable peak, or achieved bandwidth ÷ peak bandwidth.

### 4. Find which of three situations you're in

| Where the kernel sits | Meaning | What to change |
|---|---|---|
| On the bandwidth slope | Memory-bound and already using bandwidth well | Move fewer bytes: tile for reuse, fuse, use smaller data types |
| Near the compute roof | Compute-bound and efficient | Use a higher roof (tensor/matrix units, lower precision) or do less work |
| Below both roofs | Something else limits it | Profile: parallelism, latency hiding, instruction overhead, bank conflicts, divergence, launch overhead |

The third case is the most common and needs the profiler: occupancy and stall reasons on GPUs, top-down analysis and cache misses on CPUs, lock and DMA wait events on AIE.

### 5. Change one thing, then verify
One change per experiment so the effect has one cause. After each: correctness check, then timing. Keep a log (change, result, explanation); it becomes your interview story and your write-up.

### 6. Know when to stop
Stop when you're close to the relevant roof (typically 70–90% for real kernels), close to a strong library, or when the next gain costs more complexity than it's worth. Use Amdahl: a kernel taking 5% of total runtime isn't worth weeks.

### 🔬 P2: Beyond one kernel
- **Whole-program view first:** profile the end-to-end workload (Nsight Systems, perf, runtime traces) and optimise the kernels that dominate; launch gaps and host overhead are often bigger than kernel inefficiency.
- **Microbenchmarks:** measure your own peak FLOP/s and bandwidth; datasheet numbers are optimistic.
- **Performance portability:** keep tunables (tile sizes, stages) as parameters so the same kernel can be retuned for the next hardware.

## In my work

On AIE the same loop applies, with different instruments. The model step asks whether data fits in tile memory and whether DMA bandwidth into the array can keep the cores busy. The profile step uses simulator or hardware event traces to see whether cores stall on locks (waiting for data) and whether the inner loop reaches its expected initiation interval. Prompts to answer in your own words:
- When a VLIW kernel is slow, how do you tell a scheduling problem (poor II) from a data-starvation problem (lock stalls)?
- Why is "measure properly" harder on a shared laptop NPU than on a dedicated GPU?

## Across the industry

| Step | NVIDIA GPU | AMD GPU | CPU | AMD AIE / XDNA |
|---|---|---|---|---|
| Timeline | Nsight Systems | rocprof / Omnitrace | perf, VTune | runtime traces |
| Kernel profile | Nsight Compute | Omniperf | perf, VTune, uarch counters | AIE event trace, compiler reports (II) |
| Reference | cuBLAS, cuDNN | hipBLASLt, MIOpen | MKL, OpenBLAS, oneDNN | NumPy/PyTorch reference, vendor kernels |
| Typical "below both roofs" cause | low occupancy, uncoalesced loads, bank conflicts | same + wave64 assumptions | dependency chains, cache/TLB misses | lock stalls, DMA under-feeding, poor II |

## Gotchas

- **Timing asynchronous launches without synchronising** measures launch time, not kernel time.
- **Benchmarking with toy sizes** that fit in cache gives numbers that don't hold at real sizes.
- **Comparing against a weak baseline** makes any change look good; compare with a vendor library too.
- **Changing several things at once** hides which one helped (or which one broke correctness).
- **Optimising a kernel that isn't the bottleneck** of the whole application.

## Recall
- Q:: First step before optimising a kernel? ;; A:: A correct, tested baseline plus a reference implementation to compare results and speed.
- Q:: What tells you whether a kernel is compute- or memory-bound? ;; A:: Its arithmetic intensity relative to the machine's ridge point (roofline), confirmed by profiling.
- Q:: Three things to raise arithmetic intensity? ;; A:: Tiling for reuse, fusing kernels to keep intermediates on-chip, using narrower data types.
- Q:: Why change one thing at a time? ;; A:: So each speed-up (or slowdown) can be attributed to a cause.
- Q:: How should you report a speed-up? ;; A:: As achieved FLOP/s or bandwidth vs the roofline bound and vs a baseline, with run count and variance.

## You can now…
- [ ] Explain the measure → model → profile → change → verify loop and why each step matters.
- [ ] Decide from the roofline which of the three situations a kernel is in and what to change.
- [ ] Benchmark a kernel correctly (warm-up, synchronisation, repeats, efficiency).
- [ ] Say when to stop optimising.

## References
- NVIDIA, *Nsight Compute Kernel Profiling Guide* (metrics and the roofline view).
- S. Williams et al., *Roofline: An Insightful Visual Performance Model*, CACM 2009.
- Brendan Gregg, *Systems Performance* (2nd ed.), methodology chapters.
