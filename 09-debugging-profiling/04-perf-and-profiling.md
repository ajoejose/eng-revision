---
title: "perf and profiling"
tier: core
crash: 1w
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# perf and profiling

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** perf stat/record/report, flame graphs, hardware counters, top-down analysis, linking counters to the roofline

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- `perf stat` counts hardware events (cycles, instructions, cache misses, branch misses) for a whole run.
- `perf record -g` samples where time goes; `perf report` or **flame graphs** show hot call stacks.
- IPC (instructions per cycle) hints at the bottleneck: low IPC with many cache misses → memory-bound; high IPC → compute-bound.
- Top-down analysis (TMA, `perf stat --topdown`) splits cycles into front-end bound, bad speculation, back-end bound (memory/core) and retiring.
- Link counter data to the roofline: measured bytes and FLOPs give achieved arithmetic intensity.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *How do you find a program's hot spots?* — perf record -g ./prog, then perf report or a flame graph to see the functions and call paths taking most samples.
2. *What does low IPC suggest?* — Stalls: often memory latency (check cache and TLB misses), branch mispredictions or dependency chains.
3. *Explain top-down analysis.* — It classifies pipeline slots as retiring (useful work), bad speculation, front-end bound or back-end bound (memory or core), pointing to the bottleneck category first.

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
- Q:: Count cache misses for a run? ;; A:: perf stat -e cache-misses,cache-references ./prog.
- Q:: What is a flame graph? ;; A:: A visualisation of sampled call stacks where width shows time spent.
- Q:: Why build with frame pointers for perf? ;; A:: Reliable stack unwinding for call graphs.
- Q:: What is IPC? ;; A:: Instructions retired per cycle.
- Q:: Top-down level-1 categories? ;; A:: Retiring, bad speculation, front-end bound, back-end bound.

## You can now…
- [ ] TODO

## References
TODO
