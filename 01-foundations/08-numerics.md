---
title: "Numerics and floating point"
tier: core
crash: 1w
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Numerics and floating point

> **Prereqs:** [number systems](01-number-systems.md) · **Home of:** floating point and numerical error · **Used by:** [number formats](../10-dl-fundamentals/06-number-formats.md), [numerical validation](../16-production-engineering/02-numerical-validation.md), [reductions and softmax](../15-kernels-hpc/06-reductions-and-softmax.md)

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

Every kernel result differs slightly from the "true" answer, and different but correct kernels differ from each other. Without understanding floating point you can't tell a real bug from rounding noise, choose tolerances, or know why parallel sums are non-deterministic. Numerics also explain why softmax subtracts the max and why low-precision formats need wide accumulators.

## Mental model

A ruler whose markings get farther apart as numbers get bigger: near zero you can measure finely, near a million only in coarse steps. Every calculation snaps its result to the nearest mark (rounding). Adding a tiny number to a huge one can snap right back to the huge one.

```
 IEEE-754 float32:  sign (1) | exponent (8, bias 127) | mantissa (23)
 value = (−1)^s × 1.m × 2^(e−127)
 spacing (ULP) at 1.0 ≈ 1.19e−7;  at 1e6 ≈ 0.0625;  at 1.68e7: 2.0 (integers stop being exact)
```

**Where the analogy breaks:** near zero the ruler has special fine markings (denormals), and there are special values (Inf, NaN) that aren't on the ruler at all.

## Core concepts

### 1. Representation
Sign, biased exponent, mantissa with an implicit leading 1 for normal numbers. Special values: ±0, ±∞, NaN (NaN ≠ NaN), and **denormals** (gradual underflow, often slow or flushed to zero on accelerators).

### 2. Rounding and ULP
Each operation is computed exactly and then rounded (default: round to nearest, ties to even). Error per operation ≤ ½ ULP; relative error ≤ unit roundoff u (2⁻²⁴ for FP32). The **ULP** distance is a good way to compare floats.

### 3. Non-associativity
(a + b) + c ≠ a + (b + c) in general. Different summation orders (sequential, tree, blocked, parallel atomics) give different results; all may be correct within error bounds.

### 4. Cancellation and absorption
Subtracting nearly equal numbers loses significant digits (catastrophic cancellation); adding a small number to a large one can lose it entirely (absorption). Reformulate (x² − y² = (x − y)(x + y)), sort or block sums, or use compensated (Kahan) summation.

### 5. FMA
Fused multiply-add computes a·b + c with one rounding: more accurate and faster, but it changes results compared with separate multiply and add, so CPU and GPU results may differ.

### 6. Error growth in reductions
Summing K values: worst-case error grows ~K·u, typical (random) ~√K·u. Blocked or tree summation reduces it; accumulating BF16 products in FP32 is essential.

### Running example
Sum 1,000,000 copies of 0.1 in FP32: a sequential loop gives about **100,958** (each addition rounds, and absorption grows as the sum gets large), while NumPy's pairwise (tree) summation gives **100,000.01** (measured with NumPy on the build machine). The same effect makes GPU (tree) and CPU (sequential) GEMM results differ in the last bits.

### 🔬 P2: Numerical analysis for kernels
Error analysis of dot products and GEMM, compensated and pairwise summation, stochastic rounding, flush-to-zero/denormals-are-zero modes, and reproducibility techniques (fixed reduction order, deterministic algorithms).

## In my work

Prompts:
- How do you set tolerances when comparing an NPU's bf16 or int8 output with an FP32 CPU reference?
- Which operations are most sensitive to accumulation order in an AIE kernel (long reductions, softmax)?

## Across the industry

| Practice | Why |
|---|---|
| FP32 accumulation for 16-bit inputs | bounds error growth |
| Tolerance-based testing (rtol/atol, ULP) | results legitimately differ |
| Deterministic modes (cuBLAS, PyTorch) | reproducibility for debugging |
| Max-subtraction in softmax | avoids overflow |

## Gotchas

- **Comparing floats with ==.**
- **Assuming parallel reductions are deterministic.**
- **Ignoring denormal performance** on CPUs and flush-to-zero on accelerators.
- **Computing variance as E[x²] − E[x]²** (cancellation).

## Recall
- Q:: Is floating-point addition associative? ;; A:: No: (a + b) + c can differ from a + (b + c).
- Q:: What does NaN == NaN return? ;; A:: False.
- Q:: What are denormals? ;; A:: Numbers below the smallest normal value with reduced precision; they fill the gap toward zero.
- Q:: Default IEEE rounding mode? ;; A:: Round to nearest, ties to even.
- Q:: Why is FMA more accurate? ;; A:: It rounds once instead of twice (after the multiply and after the add).
- Q:: How should kernels be compared numerically? ;; A:: With tolerances (relative/absolute or ULP-based) against a reference, not bit equality.

## You can now…
- [ ] Explain the IEEE-754 layout, special values and denormals.
- [ ] Explain rounding, ULP and unit roundoff.
- [ ] Explain non-associativity, cancellation and absorption with examples.
- [ ] Estimate error growth in sums and choose accumulation precision.

## References
- D. Goldberg, *What Every Computer Scientist Should Know About Floating-Point Arithmetic*, 1991.
- N. Higham, *Accuracy and Stability of Numerical Algorithms* (2nd ed.).
- IEEE 754-2019 standard (overview).
