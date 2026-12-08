---
title: "Autotuning"
tier: brief
crash: 4w
roles: [kernel]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Autotuning

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** search spaces, cost models, Triton autotune

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Optimal kernel parameters (tile sizes, unroll, warps, stages, vector width) depend on shape and hardware, so **search** them.
- Approaches: exhaustive over a small space, random or evolutionary search, or **cost models** (analytical or learned) to prune.
- Triton's `@autotune`, TVM MetaSchedule, CUTLASS profilers and vendor libraries' heuristics all do this.
- Measure carefully (warm-up, median), cache results per shape, and keep a heuristic fallback for unseen shapes.
- Restrict the space with hardware constraints (shared memory, registers) to keep search cheap.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Why can't one tile size be best for all shapes?* — Small or skinny matrices need small tiles for parallelism; large ones need large tiles for reuse; hardware limits shift the optimum too.
2. *How do you keep autotuning cheap?* — Prune with hardware constraints and a cost model, search near good defaults, and cache results by shape.
3. *What do you do for shapes never tuned?* — Use a heuristic or the nearest tuned shape's config.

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
- Q:: What does Triton autotune key on? ;; A:: Specified arguments such as problem sizes.
- Q:: TVM's autotuner? ;; A:: MetaSchedule.
- Q:: What is a learned cost model? ;; A:: A model trained on measurements to predict a config's runtime.
- Q:: Why cache tuning results? ;; A:: Tuning is expensive and results are reusable for the same shape and hardware.
- Q:: Key benchmarking practices? ;; A:: Warm-up, synchronisation, multiple runs, median.

## You can now…
- [ ] TODO

## References
TODO
