---
title: "Tiling and fusion in MLIR"
tier: core
crash: 1w
roles: [compiler]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Tiling and fusion in MLIR

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** TilingInterface, producer–consumer fusion, the Transform dialect (links 13/09)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Concepts come from [13/09 Loop transformations](../13-compilers/09-loop-transformations.md); this page is how MLIR does them.
- **TilingInterface** lets any op describe its iteration domain and produce a tiled version on slices.
- **Tile-and-fuse**: tile the consumer, then pull producers into the loop so intermediates are computed tile by tile (`scf.forall` / `scf.for` with `tensor.extract_slice`).
- The **Transform dialect** scripts these choices (which op, tile sizes, fusion, vectorisation) as IR, separating strategy from mechanism.
- Typical recipe: tile for parallelism (cores), tile for memory levels, fuse elementwise producers/consumers, then vectorise.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *How does tile-and-fuse work in MLIR?* — Tile the last op into loops over slices; for each operand produced by another tileable op, replace the slice of its result with a tiled computation of just that slice inside the loop.
2. *What is the Transform dialect for?* — Writing compiler strategies (tile, fuse, vectorise, map to hardware) as IR that drives transformations, so you can change strategy without rewriting C++ passes.
3. *Why fuse at the tensor level?* — Fusion on tensors is a value rewrite without aliasing worries, and keeps intermediates in tiles instead of full buffers.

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
- Q:: Interface enabling generic tiling? ;; A:: TilingInterface.
- Q:: Loop op for parallel tiles? ;; A:: scf.forall.
- Q:: Op that takes a slice of a tensor? ;; A:: tensor.extract_slice.
- Q:: Order: tile first or fuse first? ;; A:: Tile the consumer, then fuse producers into it.
- Q:: What does the Transform dialect separate? ;; A:: Optimisation strategy from the transformation implementations.

## You can now…
- [ ] TODO

## References
TODO
