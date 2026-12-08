---
title: "Loop analysis and dependence"
tier: core
crash: 1w
roles: [compiler]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Loop analysis and dependence

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** loop canonical forms, SCEV, LCSSA, distance and direction vectors, GCD and Banerjee tests

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Loop passes first **canonicalise**: a preheader, a single latch and exit blocks (loop-simplify), **LCSSA** form (values used outside the loop go through phis at exits).
- **SCEV** (scalar evolution) describes how values change per iteration ({start, +, step}), giving trip counts and address patterns.
- **Dependence analysis** decides whether iterations conflict: **distance** and **direction vectors** describe dependences between iterations.
- Tests: **GCD** test and **Banerjee** test on affine subscripts; inexact results must be conservative.
- Legal transformations (interchange, vectorisation, parallelisation) must preserve all dependences.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *What is a dependence distance vector?* — For a dependence between iterations i and j of a loop nest, the vector j − i; e.g. a[i][j] = a[i−1][j] gives distance (1, 0).
2. *When is loop interchange legal?* — When no dependence's direction vector becomes lexicographically negative after swapping the loops.
3. *What does SCEV provide?* — Closed-form descriptions of induction variables and addresses, enabling trip-count computation, strength reduction and dependence analysis.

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
- Q:: What is LCSSA? ;; A:: Loop-closed SSA: values defined in a loop and used outside pass through phi nodes at the loop exits.
- Q:: What does the GCD test check? ;; A:: Whether a linear equation from two subscripts can have integer solutions.
- Q:: What is a loop-carried dependence? ;; A:: A dependence between different iterations.
- Q:: Why must dependence analysis be conservative? ;; A:: Assuming no dependence when one exists would miscompile.
- Q:: SCEV notation for i starting at 0 with step 1? ;; A:: {0, +, 1}.

## You can now…
- [ ] TODO

## References
TODO
