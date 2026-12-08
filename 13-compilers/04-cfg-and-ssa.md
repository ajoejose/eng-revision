---
title: "Control flow graphs and SSA"
tier: core
crash: 72h
roles: [compiler]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Control flow graphs and SSA

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** basic blocks, CFG, SSA construction with dominance frontiers, phi nodes, out-of-SSA

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- A **basic block** is a straight-line sequence with one entry and one exit; the **control-flow graph (CFG)** connects blocks by possible jumps.
- Block A **dominates** B if every path from entry to B passes through A. The **dominance frontier** of A is where A's dominance ends: the first blocks reached that A doesn't strictly dominate.
- **SSA**: every variable is assigned exactly once. Where control flow merges, a **φ (phi)** node selects the value from the predecessor that was taken.
- Minimal SSA places φ nodes at the iterated dominance frontiers of each variable's definitions (Cytron et al.); pruned SSA skips dead ones using liveness.
- SSA makes def–use chains explicit, which makes constant propagation, DCE, GVN and register allocation simpler. Leaving SSA inserts copies (watch the lost-copy and swap problems).

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *What is a phi node?* — An instruction at the start of a merge block that picks one of its operands depending on which predecessor control came from, so each variable still has a single definition.
2. *Why are phi nodes placed at dominance frontiers?* — A definition in block A reaches every block A dominates unchanged. At the frontier, paths from outside A's region merge with paths through A, so two different definitions can meet: exactly where a φ is needed.
3. *Why do compilers use SSA?* — Each use has one reaching definition, so dataflow facts attach to values instead of variables, analyses become sparse and fast, and many optimisations become simple rewrites.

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
- Q:: Define a basic block. ;; A:: A maximal straight-line sequence of instructions with one entry at the top and one exit at the bottom.
- Q:: Define dominance. ;; A:: A dominates B if every path from the entry to B goes through A.
- Q:: What is an immediate dominator? ;; A:: The closest strict dominator of a block; the immediate dominators form the dominator tree.
- Q:: What does pruned SSA add over minimal SSA? ;; A:: It inserts a φ only where the variable is live, avoiding dead φ nodes.
- Q:: How do you leave SSA form? ;; A:: Replace each φ with copies at the end of predecessor blocks (splitting critical edges), then coalesce copies during register allocation.
- Q:: Which classic algorithm builds the dominator tree fast in practice? ;; A:: Cooper–Harvey–Kennedy's iterative algorithm, or Lengauer–Tarjan for near-linear time.

## You can now…
- [ ] TODO

## References
TODO
