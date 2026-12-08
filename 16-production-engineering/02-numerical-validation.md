---
title: "Numerical validation"
tier: core
crash: 1w
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Numerical validation

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** golden references, rtol/atol vs ULP, tolerance growth with K for bf16/fp8, NaN and denormal cases, bit-exact int8

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Validate kernels against a **golden reference** (NumPy/PyTorch in FP32 or FP64), never against themselves.
- Use **relative + absolute tolerance** (|a − b| ≤ atol + rtol·|b|) or **ULP** distance; choose tolerances from the data type and reduction length.
- Error grows with **K** (the reduction size): low-precision accumulation (BF16, FP8) needs looser tolerances or FP32 accumulation.
- Integer kernels should be **bit-exact**.
- Test edge cases: NaN/Inf, denormals, zeros, extreme values, saturation, non-multiple-of-tile sizes, random seeds.

**Must-know numbers and formulas**
- Relative error of a K-length sum ≈ √K × unit roundoff (random) up to K × unit roundoff (worst case).

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *How do you set tolerances for a BF16 GEMM test?* — Base them on BF16 precision and K (error grows roughly with √K), compare to an FP32 reference with rtol and atol, and check error statistics rather than single values.
2. *Why test non-multiple-of-tile sizes?* — Remainder handling (masks, padding) is where kernels most often go wrong.
3. *Should int8 kernels match exactly?* — Yes; integer arithmetic is deterministic, so any difference is a bug (or a rounding-mode mismatch to fix).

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
- Q:: Tolerance formula used by numpy.allclose? ;; A:: |a − b| ≤ atol + rtol·|b|.
- Q:: What is ULP distance? ;; A:: How many representable floats apart two values are.
- Q:: How does error scale with K? ;; A:: Roughly √K for random errors.
- Q:: Which values must tests include? ;; A:: NaN, Inf, denormals, zero, extremes.
- Q:: Reference precision for checks? ;; A:: FP32 or FP64.

## You can now…
- [ ] TODO

## References
TODO
