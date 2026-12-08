---
title: "IR design"
tier: brief
crash: 4w
roles: [compiler]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# IR design

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** trees vs linear vs graph IRs, levels of abstraction

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- IR shapes: **trees** (ASTs), **linear** three-address code (LLVM IR), **graphs** (sea of nodes, dataflow graphs for ML).
- Levels: high-level IRs keep structure (loops, tensors) for powerful optimisation; low-level IRs are close to the machine for codegen.
- Good IRs have clear semantics, are easy to analyse (SSA), and are verifiable.
- ML compilers need several levels: graph ops, tensor ops, loops, vectors, target instructions; MLIR makes this multi-level design first-class.
- Lowering too early loses information you can't recover (e.g. a matmul becomes plain loops).

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Why not optimise ML models directly in LLVM IR?* — By then matmuls, tensors and layouts have become loops and pointers, so fusion and tiling decisions are much harder to make.
2. *Linear vs graph IR?* — Linear IR lists instructions in blocks with explicit control flow; graph IR shows dependences directly, which suits dataflow and scheduling.
3. *What makes an IR good?* — Precise semantics, the right abstraction level for its optimisations, easy analysis (SSA, explicit dependences), and verifiability.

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
- Q:: Three IR shapes? ;; A:: Trees, linear code, graphs.
- Q:: What does 'sea of nodes' mean? ;; A:: A graph IR where operations float, ordered only by data and control dependences.
- Q:: Why multiple IR levels? ;; A:: Each optimisation needs a certain level of information.
- Q:: Risk of lowering early? ;; A:: Losing high-level information.
- Q:: Which framework makes multi-level IR first-class? ;; A:: MLIR.

## You can now…
- [ ] TODO

## References
TODO
