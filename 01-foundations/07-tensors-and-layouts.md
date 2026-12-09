---
title: "Tensors and memory layouts"
tier: core
crash: 1w
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Tensors and memory layouts

> **Prereqs:** [C language (pointers, arrays)](03-c-language.md), [linear algebra](06-linear-algebra-and-calculus.md) · **Home of:** tensor shapes, strides and layouts · **Used by:** [data movement](../15-kernels-hpc/04-data-movement.md), [data tiling](../14-mlir-ml-compilers/15-data-tiling-and-ukernels.md), [graph-level optimisations](../14-mlir-ml-compilers/08-graph-level-optimizations.md)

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

A tensor is just bytes in memory plus a description of how to find each element. That description (shape, strides, layout) decides whether loads are contiguous, whether vector and matrix units can be fed directly, and whether operations like transpose are free or expensive. Layout choices are among the most consequential decisions in ML compilers and kernels.

## Mental model

A spreadsheet stored as one long line of cells. The shape says how many rows and columns there are; strides say how many cells to skip to move one row down or one column right. Changing strides lets you read the same line of cells as a different table (a transpose or a slice) without moving anything.

```
 shape (2, 3), row-major strides (3, 1):    memory: a b c d e f
   [[a b c]                                 element (i, j) at offset 3*i + 1*j
    [d e f]]
 transpose view: shape (3, 2), strides (1, 3) → same memory, now column-wise reads
```

**Where the analogy breaks:** hardware needs some layouts physically (contiguous, aligned, blocked), so views eventually need real copies.

## Core concepts

### 1. Shape, rank, strides
Element (i₀, i₁, …) is at offset Σ iₖ·strideₖ from the base. Row-major (C) strides for shape (D₀, D₁, D₂) are (D₁·D₂, D₂, 1); column-major (Fortran, BLAS) reverse that.

### 2. Views and contiguity
Slicing, transposing, expanding and some reshapes create views by changing shape/strides. A tensor is contiguous if its strides match the row-major ones; many kernels require contiguity, which forces a copy (`.contiguous()`).

### 3. Broadcasting
Size-1 dimensions stretch to match (stride 0), so (N, C) + (C,) works without materialising copies.

### 4. Image and activation layouts
**NCHW** (channels first: each channel's plane contiguous) vs **NHWC** (channels last: all channels of a pixel contiguous). NHWC suits convolutions as GEMMs over channels and most tensor-core kernels; NCHW suits per-channel operations.

### 5. Blocked and hardware layouts
Tile a dimension and store tiles together: NCHW16c (16 channels innermost), tiled matrices (e.g. 16×16 blocks), and vendor weight formats matched to matrix-unit shapes. Compilers insert pack/unpack ops to convert ([data tiling](../14-mlir-ml-compilers/15-data-tiling-and-ukernels.md)).

### Running example
A 4096 × 4096 BF16 weight stored row-major: reading it by rows streams contiguously; a transpose view reads it with stride 4096 × 2 B = 8 KB between consecutive elements, which wrecks cache and DMA efficiency. Packing it once into 64×64 blocks (each block contiguous) lets an accelerator DMA whole tiles with single descriptors.

### 🔬 P2: Layout algebra
CuTe layouts (shape + stride hierarchies with composition and complement), MLIR's affine and strided layouts for memrefs, swizzled layouts for bank-conflict-free shared memory, and Triton's linear layouts.

## In my work

Prompts:
- What layouts do AIE kernels expect for int8 matmul operands, and where do memory-tile DMAs reshape data into them?
- How would you choose between converting layouts once (pack) and reading with strided DMA every time?

## Across the industry

| Framework | Default layout | Notes |
|---|---|---|
| PyTorch | NCHW (strided tensors), channels_last option | views via strides |
| TensorFlow | NHWC | |
| oneDNN | blocked formats (e.g. nChw16c) | chosen per primitive |
| CUTLASS / CuTe | layout objects | hierarchical layouts |

## Gotchas

- **Assuming `.view()`/reshape never copies.**
- **Transposed views passed to kernels expecting contiguous data.**
- **Layout mismatches between framework and accelerator** inserting hidden copies.

## Recall
- Q:: Offset of element (i, j) in a row-major M×N matrix? ;; A:: i·N + j.
- Q:: What is a stride? ;; A:: How many elements (or bytes) to skip to move one step along a dimension.
- Q:: What stride does broadcasting use for an expanded dimension? ;; A:: 0.
- Q:: What is a blocked layout? ;; A:: A layout that splits a dimension into tiles stored together, e.g. NCHW16c groups 16 channels innermost.
- Q:: When does reshape need a copy? ;; A:: When the requested shape can't be expressed with strides over the existing memory, e.g. after a transpose.
- Q:: Column-major offset of (i, j) in M×N? ;; A:: j·M + i.

## You can now…
- [ ] Compute offsets from shape and strides, row- and column-major.
- [ ] Explain views, contiguity and broadcasting.
- [ ] Compare NCHW, NHWC and blocked layouts.
- [ ] Decide when to pack a tensor into a hardware layout.

## References
- PyTorch documentation: tensor views and memory format (channels_last).
- NVIDIA CuTe documentation: layouts.
- oneDNN documentation: memory format propagation.
