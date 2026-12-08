---
title: "Graph algorithms for compilers"
tier: core
crash: 1w
roles: [compiler]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Graph algorithms for compilers

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** dominator trees, liveness, interference graph colouring, DAG scheduling and critical path, interval graphs

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- **Dominator trees** (Cooper–Harvey–Kennedy or Lengauer–Tarjan) underpin SSA construction, loop detection and code motion.
- **Natural loops** are found from back edges (an edge to a dominator).
- **Interference graphs** + colouring model register allocation; **interval graphs** model live ranges in linear scan and buffer reuse.
- **DAG scheduling**: list scheduling by priority (critical path length) for instruction and kernel scheduling.
- Topological sort, SCCs (call graphs, recursion) and shortest/longest paths appear throughout.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *How are loops found in a CFG?* — Compute dominators; a back edge n → h where h dominates n defines a natural loop with header h, containing h and the nodes that reach n without passing through h.
2. *Why model register allocation as graph colouring?* — Values live at the same time interfere and need different registers; k registers means colouring the interference graph with k colours.
3. *What priority does list scheduling use?* — Usually the critical path: the longest latency path from the instruction to the end, so long chains start first.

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
- Q:: What is a back edge? ;; A:: An edge whose target dominates its source.
- Q:: Liveness intervals are used by? ;; A:: Linear-scan register allocation and memory planning.
- Q:: Is optimal graph colouring easy? ;; A:: No, it's NP-hard; compilers use heuristics.
- Q:: What is the critical path in a DAG? ;; A:: The longest path by latency.
- Q:: Where do SCCs appear in compilers? ;; A:: Call graphs (recursion) and loop nests.

## You can now…
- [ ] TODO

## References
TODO
