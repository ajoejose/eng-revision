---
title: "Runbook: bringing up a new op"
tier: brief
crash: 4w
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Runbook: bringing up a new op

> **Prereqs:** [lowering pipeline](../14-mlir-ml-compilers/05-lowering-pipeline.md), [AIE programming](../12-parallel-programming/07-aie-programming.md) · **Home of:** new-op bring-up runbook · **Used by:** [numerical validation](02-numerical-validation.md), [compiler testing](01-compiler-testing.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Bringing up a new operator end to end: **spec → reference → frontend → lowering → kernel → runtime → validation → performance**.
- Write the spec (semantics, shapes, dtypes, edge cases) and a NumPy reference first.
- Frontend: map the ONNX/torch op to the compiler's dialect (or decompose into existing ops if fast enough).
- Lower and tile it; write or generate the kernel (e.g. AIE kernel via IRON/mlir-aie); add runtime plumbing.
- Validate against the reference across shapes and dtypes, then measure against the roofline and add regression tests.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *First question when adding a new op?* — Can it be decomposed into existing well-optimised ops with acceptable performance? If so, do that before writing a custom kernel.
2. *What do you need before writing the kernel?* — A precise spec of semantics and edge cases and a trusted reference implementation.
3. *When is the op done?* — Correct against the reference across shapes and dtypes, within a target fraction of the roofline, with regression and performance tests in CI.

</details>
<!-- p0:end -->

---

<!-- brief page: keep the 2-minute box plus short, complete basics. Drop sections that don't apply. -->

## Why it exists
New models bring new ops (a new activation, a rotary-embedding variant, a fused attention form). Adding one to an NPU compiler touches every layer, and skipping a step (no reference, no edge-case tests) causes weeks of debugging later. This runbook is also a strong answer to the design-round question "how would you add support for op X?".

## Mental model
```
spec → reference → frontend → (decompose?) → lowering + tiling → kernel → runtime → validation → performance → tests
```
Ship the simplest correct version first (decomposition), then optimise only if the op shows up in profiles.

## Core concepts
1. **Spec**: exact semantics from the ONNX/ATen definition: broadcasting, dtypes, attributes, edge cases (empty tensors, NaN/Inf, negative axes, overflow, rounding).
2. **Reference**: NumPy/PyTorch implementation; random + edge-case inputs; tolerances per dtype.
3. **Frontend**: import from ONNX/torch into the compiler's dialect (torch-mlir, ONNX importer); add shape inference.
4. **Decompose first**: express the op with existing ops (e.g. GELU-tanh as mul/add/tanh). If performance is acceptable, stop.
5. **Lowering and tiling**: implement `TilingInterface` (or lower to `linalg.generic`) so generic tiling, fusion and bufferization apply; decide which dims map to cores and what each tile needs in local memory.
6. **Kernel**: write the per-core kernel (AIE API / intrinsics in C++, called from an IRON design), vectorised, handling remainders; transcendental ops via LUT or polynomial approximation.
7. **Runtime**: data-movement patterns (DMA sizes, strides), argument passing, host-side runtime sequence; integrate into the execution provider.
8. **Validation**: compare to the reference across shapes (incl. odd sizes), dtypes and layouts; ULP or relative/absolute tolerance; whole-model accuracy check if numerics changed.
9. **Performance**: FLOPs/bytes → roofline target; measure; fuse with neighbours if memory-bound.
10. **Tests**: lit/FileCheck for lowering, functional tests on hardware or simulator, a benchmark in the perf suite.

## In my work
Typical example: a model adds a new activation right after a matmul. The fastest route is often not a separate kernel at all but adding it to the matmul's epilogue on the AIE core, so the decision at step 4/5 is "standalone kernel vs epilogue fusion", made from the profile.

## Across the industry
| Stack | Usual route for a new op |
|---|---|
| PyTorch 2 | decomposition to core ATen / prims; Inductor generates the kernel |
| TensorRT | plugin (custom kernel) if not supported |
| ONNX Runtime | contrib op + EP kernel, or CPU fallback |
| IREE / MLIR | linalg.generic or new op with interfaces |

## Gotchas
- Spec edge cases (rounding mode of an int cast, NaN propagation in max) cause most mismatches.
- A CPU fallback for one op can cost more than the op itself (device ↔ host copies).
- Test odd sizes: everything works at 128 and breaks at 127.

## Recall
- Q:: Steps in order? ;; A:: Spec, reference, frontend, lowering, kernel, runtime, validation, performance.
- Q:: Why decompose first? ;; A:: It's quicker and reuses optimised kernels.
- Q:: What tests are added? ;; A:: Correctness across shapes and dtypes plus performance benchmarks.
- Q:: Reference implementation in? ;; A:: NumPy or PyTorch.
- Q:: What defines 'fast enough'? ;; A:: A target fraction of the roofline or of a baseline.

## You can now…
- [ ] Walk through the ten steps for a concrete new op
- [ ] Decide between decomposition, standalone kernel and epilogue fusion
- [ ] Write a validation plan with tolerances and edge cases

## References
- ONNX operator specifications
- PyTorch documentation: core ATen IR and decompositions
- AMD mlir-aie / IRON programming guide
