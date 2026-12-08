---
title: "CUDA patterns"
tier: core
crash: 1w
roles: [kernel]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# CUDA patterns

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** warp-shuffle reduction, scan, transpose, tiled shared-memory GEMM, softmax

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- **Reduction**: each thread sums several elements, then warp shuffles, then shared memory across warps, then one atomic or a second pass.
- **Scan** (prefix sum): work-efficient Blelloch or warp-level scans, used in compaction and sorting.
- **Transpose**: load a tile into shared memory coalesced, write it out coalesced, pad the tile (`[32][33]`) to avoid bank conflicts.
- **Tiled GEMM**: each block loads A and B tiles into shared memory, each thread computes a small register tile, loop over K (then tensor cores, double buffering).
- **Softmax per row**: one warp or block per row, online max/sum in registers, one read and one write.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Write the structure of a fast CUDA reduction.* — Grid-stride loop for per-thread partial sums → __shfl_down_sync within each warp → lane 0 writes to shared memory → first warp reduces those → atomicAdd (or a second kernel) for the global result.
2. *Why does a naive transpose run slowly?* — Either reads or writes are strided across threads (uncoalesced); staging through a padded shared-memory tile makes both coalesced.
3. *How does each thread in a tiled GEMM increase reuse?* — It computes a small block of outputs (e.g. 8×8) in registers, so each value loaded from shared memory feeds several FMAs.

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
- Q:: Why grid-stride loops? ;; A:: One kernel handles any size and each thread does enough work to amortise overhead.
- Q:: Padding trick for transpose? ;; A:: Declare tile[32][33].
- Q:: What does a scan compute? ;; A:: Prefix sums.
- Q:: When use atomics in reductions? ;; A:: To combine per-block results, sparingly.
- Q:: Two levels of tiling in GEMM? ;; A:: Shared-memory tiles per block and register tiles per thread.

## You can now…
- [ ] TODO

## References
TODO
