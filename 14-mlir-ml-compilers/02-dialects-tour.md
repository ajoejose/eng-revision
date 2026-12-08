---
title: "A tour of dialects"
tier: brief
crash: 1w
roles: [compiler]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# A tour of dialects

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** func, arith, scf, affine, linalg, tensor, memref, vector, gpu, tosa, stablehlo

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- `func` (functions, calls), `arith` and `math` (scalar/vector arithmetic), `scf` (structured loops and ifs), `cf` (unstructured branches).
- `affine` (loops and accesses with affine bounds, for polyhedral-style analysis), `linalg` (structured ops on tensors or buffers with indexing maps).
- `tensor` (immutable values) vs `memref` (buffers with layout); `bufferization` connects them.
- `vector` (n-D vectors, contractions, transfers), `gpu` / `nvgpu` / `amdgpu`, `llvm` (LLVM IR in MLIR).
- Front-end dialects: `tosa`, `stablehlo`, `torch` (torch-mlir); target dialects like `aie` for the AI Engine.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *tensor vs memref?* — tensor is an immutable SSA value with no memory identity (good for optimisation); memref is a reference to a buffer with shape, layout and address space (needed for codegen).
2. *Why does linalg exist?* — It describes operations by indexing maps and iterator types, so tiling, fusion and vectorisation can be written once for all structured ops.
3. *affine vs scf?* — affine restricts bounds and indices to affine functions, enabling exact dependence analysis; scf allows arbitrary bounds with structured control flow.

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
- Q:: Dialect for structured loops? ;; A:: scf.
- Q:: Dialect for basic arithmetic? ;; A:: arith.
- Q:: Dialect representing LLVM IR? ;; A:: llvm.
- Q:: Front-end dialect from JAX/XLA? ;; A:: stablehlo.
- Q:: Dialect for n-D vector ops? ;; A:: vector.

## You can now…
- [ ] TODO

## References
TODO
