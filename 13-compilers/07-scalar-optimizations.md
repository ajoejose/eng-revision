---
title: "Scalar optimisations"
tier: core
crash: 1w
roles: [compiler]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Scalar optimisations

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** constant propagation, DCE, CSE/GVN, LICM, inlining, SROA, alias analysis

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- **Constant propagation/folding** computes values at compile time; **DCE** deletes code whose results are unused.
- **CSE / GVN** removes redundant computations by recognising equal values.
- **LICM** hoists loop-invariant computations out of loops.
- **Inlining** removes call overhead and exposes more optimisation; **SROA** splits aggregates into scalars that live in registers.
- **Alias analysis** decides whether two pointers may refer to the same memory; precise aliasing enables reordering, LICM and vectorisation.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Why is inlining so important?* — It removes call overhead and, more importantly, exposes the callee's code to the caller's constants and context so other optimisations can fire.
2. *What does alias analysis enable?* — Proving loads and stores don't conflict lets the compiler reorder, hoist, keep values in registers and vectorise.
3. *GVN vs CSE?* — CSE removes identical expressions within a region; GVN numbers values globally and finds equivalences across blocks, even through different-looking expressions.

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
- Q:: What does LICM do? ;; A:: Moves loop-invariant code out of loops.
- Q:: What does SROA do? ;; A:: Splits structs and arrays on the stack into individual scalars.
- Q:: What is DCE? ;; A:: Dead code elimination.
- Q:: Downside of too much inlining? ;; A:: Code size growth and instruction-cache pressure.
- Q:: What does restrict help alias analysis with? ;; A:: It promises no aliasing through other pointers.

## You can now…
- [ ] TODO

## References
TODO
