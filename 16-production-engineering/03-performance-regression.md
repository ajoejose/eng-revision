---
title: "Performance regression testing"
tier: brief
crash: 4w
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Performance regression testing

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** warmup, variance, pinning, CI gates, comparing traces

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
- Q:: Why median over mean? ;; A:: Robust to outliers.
- Q:: What is a performance baseline? ;; A:: Reference results from the main branch.
- Q:: Why fix GPU clocks for benchmarks? ;; A:: Boost behaviour adds variance.
- Q:: Tool for statistically sound CLI benchmarks? ;; A:: hyperfine.
- Q:: Why keep traces? ;; A:: To explain regressions.

## You can now…
- [ ] TODO

## References
TODO
