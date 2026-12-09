---
title: "Performance regression testing"
tier: brief
crash: 4w
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Performance regression testing

> **Prereqs:** [perf and profiling](../09-debugging-profiling/04-perf-and-profiling.md), [optimisation method](../15-kernels-hpc/01-optimization-method.md) · **Home of:** performance regression testing · **Used by:** [runbook: slow kernel](07-runbook-slow-kernel.md), [code review](04-code-review.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Track performance like correctness: benchmarks in CI with thresholds that fail or flag regressions.
- Reduce noise: fixed clocks where possible, warm-up, pinned CPUs, isolated machines, many runs, medians.
- Compare against a **baseline** from the main branch, using relative change and run-to-run variance.
- Keep traces and counters with results so a regression can be explained, not just detected.
- Bisect regressions like bugs.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *How do you avoid false alarms in performance CI?* — Control noise (dedicated hardware, fixed clocks, warm-up, repeats), compare medians with confidence intervals, and set thresholds above normal variance.
2. *What do you store with each benchmark result?* — Commit, hardware, software versions, settings, raw runs and a profile or trace.
3. *How do you find the commit that caused a slowdown?* — git bisect with a benchmark script that exits non-zero when slower than a threshold.

</details>
<!-- p0:end -->

---

<!-- brief page: keep the 2-minute box plus short, complete basics. Drop sections that don't apply. -->

## Why it exists
A compiler or kernel library gets slower in small steps: a pass reorder costs 2%, a heuristic change 3%. Without automated tracking nobody notices until a customer does. Performance needs the same CI discipline as correctness.

## Mental model
A benchmark result is a **noisy measurement**. A regression is a change bigger than the noise, confirmed by repetition and explained by a trace.
```
commit → build → run suite N times → median ± spread → compare to baseline → pass / flag / fail → attach traces
```

## Core concepts
- **Noise sources**: CPU frequency scaling and turbo, GPU boost clocks and thermals, other processes, memory placement (NUMA), first-run JIT/compile and cache warm-up, ASLR, background driver activity.
- **Noise control**: fixed clocks (`nvidia-smi -lgc`, CPU governor `performance`), pinned cores (`taskset`), isolated machines, warm-up iterations, sync before timing, ≥10 repetitions, report median and spread (IQR or min/max).
- **Compare**: relative change vs a rolling baseline from main; thresholds above measured noise (e.g. flag > 3%, fail > 5%); statistical tests (Mann–Whitney) for borderline cases.
- **Suite design**: microbenchmarks per kernel (fast, precise) + end-to-end models (realistic); cover production shapes; record environment (driver, firmware, compiler versions).
- **Explain**: store traces/counters (Nsight, rocprof, AIE event traces) with each run so a regression links to what changed (more DMA waits, lower occupancy).
- **Bisect**: `git bisect run` with a script that exits non-zero when the benchmark is slower than a threshold.
- **Tools**: Google Benchmark, pytest-benchmark, hyperfine (CLI), LLVM's LNT, asv (airspeed velocity).

## In my work
NPU benchmarks have extra variance from host–device transfer, driver scheduling and power states. Measuring kernel time from device-side timers or traces, not host wall clock, and keeping firmware and driver versions in the result metadata avoids chasing phantom regressions.

## Across the industry
| Project | Infrastructure |
|---|---|
| LLVM | LNT + compile-time tracker |
| PyTorch | TorchInductor dashboard (HUD), operator benchmarks |
| Chromium, V8 | perf bots with bisect automation |
| MLPerf | standardised end-to-end rules |

## Gotchas
- Mean hides outliers and bimodal results; look at the distribution.
- Benchmarks that fit in cache measure something your production workload never sees.
- Too-tight thresholds cause alert fatigue and people ignore real regressions.
- "Improvement" that comes from skipping work (wrong output) is a correctness bug; check outputs too.

## Recall
- Q:: Why median over mean? ;; A:: Robust to outliers.
- Q:: What is a performance baseline? ;; A:: Reference results from the main branch.
- Q:: Why fix GPU clocks for benchmarks? ;; A:: Boost behaviour adds variance.
- Q:: Tool for statistically sound CLI benchmarks? ;; A:: hyperfine.
- Q:: Why keep traces? ;; A:: To explain regressions.

## You can now…
- [ ] List the main noise sources and how to control them
- [ ] Design a CI performance gate with thresholds above noise
- [ ] Bisect a performance regression with a script

## References
- Google Benchmark documentation
- hyperfine documentation
- LLVM LNT documentation
- Georges et al., Statistically Rigorous Java Performance Evaluation (OOPSLA 2007)
