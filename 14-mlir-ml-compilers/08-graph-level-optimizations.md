---
title: "Graph-level optimisations"
tier: core
crash: 1w
roles: [compiler]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Graph-level optimisations

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** operator fusion, layout propagation, constant folding, memory planning

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Graph passes see whole models: **operator fusion**, **constant folding** (precompute with known weights), **CSE**, dead-op removal.
- **Layout propagation** picks data layouts (NHWC, blocked) once and removes redundant transposes.
- **Memory planning** uses tensor lifetimes to reuse buffers (interval colouring), cutting peak memory.
- Fusion rules: elementwise into producers/consumers, reductions with care, no fusion that recomputes expensive work or breaks parallelism.
- Quantisation passes fold scales and requantise between fused ops.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *When is fusion illegal or unprofitable?* — Illegal if it breaks dependences or needs a full reduction before the consumer can start; unprofitable if it recomputes expensive work, overflows on-chip memory or registers, or reduces parallelism.
2. *How does memory planning cut memory use?* — It computes each tensor's live interval and assigns non-overlapping lifetimes to the same buffer, like register allocation for memory.
3. *Why propagate layouts globally?* — Choosing per op inserts many transposes; picking a consistent layout through the graph removes them.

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
- Q:: What is constant folding at graph level? ;; A:: Evaluating ops whose inputs are all constants (e.g. weight transforms) at compile time.
- Q:: Algorithm used for buffer reuse? ;; A:: Interval scheduling or colouring over tensor lifetimes.
- Q:: What is a horizontal fusion? ;; A:: Merging independent ops that share inputs or run side by side.
- Q:: Why remove transposes? ;; A:: They're pure data movement.
- Q:: What does dead-op elimination remove? ;; A:: Ops whose results are unused.

## You can now…
- [ ] TODO

## References
TODO
