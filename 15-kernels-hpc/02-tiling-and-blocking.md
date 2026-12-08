---
title: "Tiling and blocking for kernels"
tier: core
crash: 1w
roles: [kernel]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Tiling and blocking for kernels

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** cache, shared-memory and register tiling; choosing tile sizes

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Tile for **each memory level**: DRAM → L2/shared/memory tile → L1/local memory → registers.
- Choose tile sizes so the working set fits the level (with double buffering, about half of it) and reuse is high.
- Tile shapes also need to match hardware: vector width, matrix-unit shapes (e.g. 16×16×16), cache lines and bank layout.
- Bigger tiles mean more reuse but fewer tiles to parallelise across cores and more register pressure.
- Handle edges: remainder tiles via masking, padding or separate code.

**Must-know numbers and formulas**
- Working set of a (Tm × Tk) A-tile, (Tk × Tn) B-tile, (Tm × Tn) C-tile = (Tm·Tk + Tk·Tn + Tm·Tn) × bytes.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *How do you pick tile sizes?* — Fit the tiles' working set into the target memory level (halved if double-buffered), align to hardware shapes and vector widths, keep enough tiles for parallelism, then autotune nearby options.
2. *Why tile at several levels?* — Each memory level has its own capacity and bandwidth; reuse at each level keeps the next level from becoming the bottleneck.
3. *What's the trade-off of larger tiles?* — More reuse and less traffic, but less parallelism, more register or memory pressure, and larger remainders.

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
- Q:: Memory levels to tile for on a GPU? ;; A:: Global → shared memory → registers.
- Q:: Memory levels on AIE-ML? ;; A:: DDR → memory tile → tile local memory → registers.
- Q:: Why halve capacity with double buffering? ;; A:: Two copies of each buffer must fit.
- Q:: How are edge tiles handled? ;; A:: Masking, padding or remainder code.
- Q:: Reuse of a square tile T in GEMM? ;; A:: Each element is used T times.

## You can now…
- [ ] TODO

## References
TODO
