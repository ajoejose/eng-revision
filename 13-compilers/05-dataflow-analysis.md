---
title: "Dataflow analysis"
tier: core
crash: 1w
roles: [compiler]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Dataflow analysis

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** lattices, fixpoints, liveness, reaching definitions, MLIR's dataflow framework

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- **Dataflow analysis** computes facts at each program point (live variables, reaching definitions, constants) by propagating information along the CFG until nothing changes (a **fixpoint**).
- Each analysis defines a **lattice** of values, a **transfer function** per block, a **meet** (join) at merges, and a direction (forward or backward).
- **Liveness** is backward: a variable is live if it may be used later before being redefined.
- **Reaching definitions** and **constant propagation** are forward.
- A worklist algorithm converges because transfer functions are monotone on a finite-height lattice.

**Must-know numbers and formulas**
- Liveness: in[B] = use[B] ∪ (out[B] − def[B]); out[B] = ∪ in[successors].

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *How does liveness analysis work?* — Backward: out of a block is the union of live-in of its successors; live-in is uses plus live-out minus definitions; iterate until no set changes.
2. *Why does dataflow analysis terminate?* — Transfer functions are monotone and the lattice has finite height, so values can only move one way a bounded number of times.
3. *Where is liveness used?* — Register allocation (interference), dead-code elimination, and buffer reuse in memory planning.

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
- Q:: Is liveness forward or backward? ;; A:: Backward.
- Q:: Is reaching definitions forward or backward? ;; A:: Forward.
- Q:: What is a fixpoint? ;; A:: A state where another iteration changes nothing.
- Q:: What does the meet operator do? ;; A:: Combines facts at control-flow merges.
- Q:: Efficient way to iterate? ;; A:: A worklist of blocks whose inputs changed.

## You can now…
- [ ] TODO

## References
TODO
