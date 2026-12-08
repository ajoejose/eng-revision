---
title: "Runbook: bringing up a new op"
tier: brief
crash: 4w
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Runbook: bringing up a new op

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** ONNX op → MLIR → AIE kernel → runtime → validation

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
- Q:: Steps in order? ;; A:: Spec, reference, frontend, lowering, kernel, runtime, validation, performance.
- Q:: Why decompose first? ;; A:: It's quicker and reuses optimised kernels.
- Q:: What tests are added? ;; A:: Correctness across shapes and dtypes plus performance benchmarks.
- Q:: Reference implementation in? ;; A:: NumPy or PyTorch.
- Q:: What defines 'fast enough'? ;; A:: A target fraction of the roofline or of a baseline.

## You can now…
- [ ] TODO

## References
TODO
