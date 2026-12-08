---
title: "Loop transformations"
tier: core
crash: 1w
roles: [compiler, kernel]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Loop transformations

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** tiling, interchange, fusion and fission, unrolling, software pipelining, polyhedral basics

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- **Tiling** (blocking) splits loops into blocks that fit a memory level, raising reuse; the core ML-compiler transform.
- **Interchange** reorders loops for unit stride; **fusion** merges loops (less memory traffic); **fission** splits them (enables vectorisation or parallelism).
- **Unrolling** reduces loop overhead and exposes ILP; **software pipelining** overlaps iterations (key for VLIW like AIE).
- Legality comes from dependence analysis; profitability from cost models (cache sizes, registers, vector width).
- The **polyhedral model** represents loop nests as integer sets and affine schedules so combinations of these transforms can be found together.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Why tile a matmul loop nest?* — So the working set of each tile fits in cache or local memory, reusing each loaded element many times instead of streaming from DRAM.
2. *When does loop fusion hurt?* — When the fused body needs too many registers or cache space, or prevents vectorisation or parallelism.
3. *What is software pipelining?* — Overlapping consecutive iterations so loads, math and stores of different iterations run in the same cycles, achieving a low initiation interval.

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
- Q:: What does loop interchange change? ;; A:: The nesting order of loops.
- Q:: Fusion vs fission? ;; A:: Merging loops vs splitting one loop into several.
- Q:: Main benefit of unrolling? ;; A:: Less loop overhead and more independent instructions.
- Q:: What does the polyhedral model represent? ;; A:: Iteration domains and dependences as integer polyhedra with affine schedules.
- Q:: Where does tiling legality come from? ;; A:: Dependence analysis.

## You can now…
- [ ] TODO

## References
TODO
