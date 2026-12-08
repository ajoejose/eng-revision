---
title: "Tensors and memory layouts"
tier: core
crash: 1w
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Tensors and memory layouts

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** shape, rank, strides, row- vs column-major, NCHW vs NHWC, blocked layouts, views, broadcasting

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- A tensor is a block of memory plus **shape** and **strides**: element (i, j, …) lives at offset Σ indexₖ × strideₖ.
- **Row-major** (C) stores the last index contiguously; **column-major** (Fortran, BLAS) stores the first. The same bytes can be read as A or Aᵀ by swapping strides.
- Image layouts: **NCHW** (channels-first, common in PyTorch) vs **NHWC** (channels-last, better for many hardware convs); **blocked** layouts (e.g. NCHW16c) tile channels to match vector width.
- **Views** (slice, transpose, reshape when possible) change shape/strides without copying; non-contiguous views may force a copy later.
- **Broadcasting** stretches size-1 dimensions (stride 0) so shapes like (N, C) + (C,) work without materialising copies.

**Must-know numbers and formulas**
- Row-major strides for shape (D0, D1, D2): (D1·D2, D2, 1) elements.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Why do accelerators care about layout?* — Vector and matrix units load contiguous chunks; a layout that puts the reduction or vector dimension contiguous avoids gathers and gives full-width loads.
2. *How is transpose free in many frameworks?* — It just swaps strides in the view; the data is copied only when an op needs contiguous memory.
3. *NCHW vs NHWC?* — NCHW keeps each channel's image plane contiguous; NHWC keeps all channels of a pixel contiguous, which suits convs implemented as GEMMs over channels and most tensor-core kernels.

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
- Q:: Offset of element (i, j) in a row-major M×N matrix? ;; A:: i·N + j.
- Q:: What is a stride? ;; A:: How many elements (or bytes) to skip to move one step along a dimension.
- Q:: What stride does broadcasting use for an expanded dimension? ;; A:: 0.
- Q:: What is a blocked layout? ;; A:: A layout that splits a dimension into tiles stored together, e.g. NCHW16c groups 16 channels innermost.
- Q:: When does reshape need a copy? ;; A:: When the requested shape can't be expressed with strides over the existing memory, e.g. after a transpose.
- Q:: Column-major offset of (i, j) in M×N? ;; A:: j·M + i.

## You can now…
- [ ] TODO

## References
TODO
