---
title: "Numerical validation"
tier: core
crash: 1w
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Numerical validation

> **Prereqs:** [numerics](../01-foundations/08-numerics.md), [number formats](../10-dl-fundamentals/06-number-formats.md), [quantisation](../10-dl-fundamentals/07-quantization.md) · **Home of:** validating numerical results · **Used by:** [compiler testing](01-compiler-testing.md), [quantised kernels](../15-kernels-hpc/10-quantized-kernels.md)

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

Kernels and compilers legitimately produce results that differ from a reference: different summation orders, FMA, lower precision. Tests must accept correct-but-different results while catching real bugs. Choosing references and tolerances well is the difference between a flaky test suite and one that catches real errors.

## Mental model

Checking a measurement against a trusted instrument, with an error budget. You decide in advance how far apart two correct measurements can be (based on the instruments' precision and how many steps went into the measurement); anything beyond that is a defect.

```python
want = ref(a, b)                                  # FP32/FP64 NumPy reference
err  = np.abs(got.astype(np.float64) - want)
tol  = atol + rtol * np.abs(want)                 # rtol/atol from dtype and K
bad  = err > tol
assert not bad.any(), f"{bad.sum()} mismatches, max err {err.max():.3g} at {np.argmax(err)}"
```

**Where the analogy breaks:** errors aren't independent; some inputs (cancellation, large K, outliers) produce much larger legitimate errors than typical, so tests need adversarial inputs as well as random ones.

## Core concepts

### 1. References
Compute in higher precision (FP32 or FP64) with a trusted implementation (NumPy, PyTorch CPU). For quantised paths, an integer reference implementing the same scales and rounding.

### 2. Tolerances
Mixed absolute and relative: |got − want| ≤ atol + rtol·|want|. Typical starting points: FP32 ~1e-5 relative; BF16 ~1e-2; FP8 larger; scale with reduction length K (error grows roughly as √K × unit roundoff). ULP-based comparisons are precise for single operations.

### 3. Integer and quantised outputs
Should be bit-exact versus an integer reference with identical rounding (round-half-even vs half-away-from-zero) and saturation. A single-LSB difference usually means a rounding-mode mismatch.

### 4. Input design
Random inputs (several seeds, several distributions), plus edge cases: zeros, ones, large magnitudes, negative values, NaN/Inf propagation, denormals, saturation boundaries (±127), non-multiple-of-tile shapes, and size-1 dimensions.

### 5. Reporting
Report the number of mismatches, maximum and mean error, and the location of the worst element (index, tile); localisation makes debugging fast.

### 6. Model-level checks
Compare layer by layer (activation statistics, cosine similarity) when a whole model diverges; end-task metrics (accuracy, perplexity) for quantised models.

### Running example
Validating a BF16 GEMM (K = 4096) against an FP32 reference: per-element error grows with K, so use rtol ≈ 1e-2 and atol scaled by √K·(typical |a·b|); test sizes 1, 197, 4096 and inputs with large dynamic range. For an int8 GEMM with requantisation: exact match against a NumPy integer implementation, with explicit tests at ±127 saturation.

### 🔬 P2: Statistical validation
Error distribution analysis instead of max error, comparison against multiple references to bound the "true" result, deterministic reduction modes for reproducibility, and numerics of mixed-precision accumulation (e.g. FP8 with periodic FP32 promotion).

## In my work

Prompts:
- What tolerances would you use to compare NPU bf16 outputs with a CPU FP32 reference for a transformer layer?
- How do you prove an int8 mismatch is a rounding-mode difference and not a bug?

## Across the industry

| Tool | Default comparison |
|---|---|
| numpy.allclose / testing.assert_allclose | atol + rtol × abs(b) |
| torch.testing.assert_close | dtype-dependent defaults |
| ONNX Runtime tests | per-op tolerances |

## Gotchas

- **Comparing with == for floats.**
- **One tolerance for all dtypes and sizes.**
- **Only random inputs** (miss edge cases).
- **Reference computed in the same low precision** as the kernel.

## Recall
- Q:: Tolerance formula used by numpy.allclose? ;; A:: |a − b| ≤ atol + rtol·|b|.
- Q:: What is ULP distance? ;; A:: How many representable floats apart two values are.
- Q:: How does error scale with K? ;; A:: Roughly √K for random errors.
- Q:: Which values must tests include? ;; A:: NaN, Inf, denormals, zero, extremes.
- Q:: Reference precision for checks? ;; A:: FP32 or FP64.

## You can now…
- [ ] Choose a reference and tolerances for a given dtype and reduction size.
- [ ] Validate integer/quantised kernels bit-exactly.
- [ ] Design inputs that exercise edge cases.
- [ ] Report and localise mismatches.

## References
- N. Higham, *Accuracy and Stability of Numerical Algorithms*.
- NumPy and PyTorch testing documentation (assert_allclose, assert_close).
- TensorFlow/XLA and PyTorch OpInfo numerical testing practices.
