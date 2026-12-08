---
title: "The lowering pipeline"
tier: core
crash: 72h
roles: [compiler]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# The lowering pipeline

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** graph → tensor → buffer → loops → vector → LLVM or target; trace one linalg.matmul

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- A typical ML pipeline: framework graph (torch / tosa / stablehlo) → **linalg on tensors** → **bufferization** (tensors → memrefs) → loops (**scf / affine**) → **vector** → **llvm** or a target dialect.
- **Fusion and tiling** happen on linalg, where ops still describe what they compute (indexing maps, iterator types).
- **Bufferization** decides memory: which tensors become buffers, which updates can happen in place.
- **Vectorisation** turns inner tiles into vector ops that map onto SIMD or matrix units; lowering then targets LLVM, SPIR-V, NVVM or an accelerator dialect such as `aie`.
- Debug a pipeline with `--mlir-print-ir-after-all` and reproduce a failing step with `mlir-opt` on the printed IR.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Trace linalg.matmul to hardware.* — linalg.matmul on tensors → tile (and fuse) into loops over smaller matmuls → bufferize → scf.for loops over memref subviews → vectorise the inner tile (vector.contract) → lower to LLVM intrinsics or a target dialect → codegen.
2. *Why tile before bufferization?* — On tensors, tiling and fusion are pure value rewrites with no aliasing concerns; after bufferization you must reason about memory and in-place updates.
3. *Where do you fuse elementwise ops into a matmul?* — At the linalg level, by fusing producer/consumer ops into the tiled loop so the intermediate stays in a tile instead of a full tensor.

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
- Q:: What does bufferization do? ;; A:: Converts tensor values into memref buffers, deciding allocations, copies and in-place updates.
- Q:: Which dialect describes structured ops with indexing maps? ;; A:: linalg.
- Q:: What dialect represents SIMD-like operations before LLVM? ;; A:: vector.
- Q:: Which flag prints the IR after every pass? ;; A:: --mlir-print-ir-after-all.
- Q:: What does linalg tiling produce? ;; A:: Loops (scf.for or scf.forall) over smaller linalg ops on slices of the original operands.
- Q:: Name two frontend dialects that feed linalg. ;; A:: tosa and stablehlo (also torch via torch-mlir).

## You can now…
- [ ] TODO

## References
TODO
