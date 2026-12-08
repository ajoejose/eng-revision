---
title: "Numerics and floating point"
tier: core
crash: 1w
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Numerics and floating point

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** IEEE-754, rounding modes, denormals, NaN/Inf, FMA, catastrophic cancellation, why accumulation order matters, ULP

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- IEEE-754 floats = sign, exponent, mantissa; values are not evenly spaced, and spacing (the **ULP**) grows with magnitude.
- Every operation **rounds** (default: round to nearest even), so floating-point addition is **not associative**: changing the summation order changes the result.
- Special values: ±0, ±∞, NaN (NaN ≠ NaN), and **denormals** that fill the gap near zero (often slow or flushed to zero on accelerators).
- **Catastrophic cancellation**: subtracting nearly equal numbers loses most significant digits.
- **FMA** computes a·b + c with one rounding (more accurate, and faster). Parallel reductions reorder sums, so compare results with tolerances, not equality.

**Must-know numbers and formulas**
- FP32 machine epsilon ≈ 1.19 × 10⁻⁷ (≈7 decimal digits); BF16 ≈ 7.8 × 10⁻³; FP16 ≈ 9.8 × 10⁻⁴.
- FP32 max ≈ 3.4 × 10³⁸; e^x overflows FP32 above x ≈ 88.7.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Why does a GPU sum differ from a CPU sum of the same array?* — Different summation order (tree vs sequential) changes rounding, because floating-point addition isn't associative.
2. *What is a ULP?* — Unit in the last place: the gap between adjacent representable floats at a given magnitude; a good measure of floating-point error.
3. *Why compute x² − y² as (x − y)(x + y)?* — Squaring then subtracting nearly equal large numbers suffers catastrophic cancellation; factoring avoids it.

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
- Q:: Is floating-point addition associative? ;; A:: No: (a + b) + c can differ from a + (b + c).
- Q:: What does NaN == NaN return? ;; A:: False.
- Q:: What are denormals? ;; A:: Numbers below the smallest normal value with reduced precision; they fill the gap toward zero.
- Q:: Default IEEE rounding mode? ;; A:: Round to nearest, ties to even.
- Q:: Why is FMA more accurate? ;; A:: It rounds once instead of twice (after the multiply and after the add).
- Q:: How should kernels be compared numerically? ;; A:: With tolerances (relative/absolute or ULP-based) against a reference, not bit equality.

## You can now…
- [ ] TODO

## References
TODO
