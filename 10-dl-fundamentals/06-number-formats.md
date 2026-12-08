---
title: "Number formats"
tier: core
crash: 72h
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Number formats

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** FP32, TF32 (a compute mode), FP16, BF16, FP8 (E4M3/E5M2; OCP vs FNUZ), MX formats (E8M0 scale per 32), NVFP4 (E4M3 scale per 16), INT8, INT4; timeline

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Floating point = sign × mantissa × 2^exponent. **Exponent bits set range; mantissa bits set precision.**
- **BF16** keeps FP32's 8-bit exponent (same range, less precision), so it trains without loss scaling; **FP16** has more precision but a small range (max 65504).
- **FP8** comes in two shapes: **E4M3** (more precision, for weights and activations) and **E5M2** (more range, for gradients). OCP and AMD's FNUZ variants encode special values differently.
- **Block scaling** (MX formats, NVFP4) shares one scale across a small block of values so 8-, 6- and 4-bit numbers keep usable range.
- Low-precision inputs are **accumulated in higher precision**: FP32 for FP16/BF16/FP8, INT32 for INT8. **TF32** is a tensor-core compute mode, not a storage format.

**Must-know numbers and formulas**
- FP32 1/8/23 · TF32 1/8/10 · FP16 1/5/10 · BF16 1/8/7 · FP8 E4M3 1/4/3 (OCP max 448) · E5M2 1/5/2 (max 57344) · FP4 E2M1 (max 6).
- MXFP8/6/4: E8M0 scale per 32 values; NVFP4: E4M3 scale per 16 values *(verify)*.
- INT8: −128…127, accumulate in INT32.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *BF16 or FP16 for training, and why?* — BF16: same exponent range as FP32, so gradients rarely overflow or underflow and no loss scaling is needed. FP16 needs loss scaling because of its small range.
2. *Why two FP8 formats?* — Forward tensors need precision (E4M3); gradients need range (E5M2). One format can't serve both well at 8 bits.
3. *What problem does block scaling (MX, NVFP4) solve?* — At 4–8 bits a single per-tensor scale can't cover outliers and small values together. A shared scale per small block adapts range locally with little storage overhead.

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
- Q:: Bit layout of BF16? ;; A:: 1 sign, 8 exponent, 7 mantissa bits.
- Q:: Bit layout of FP16 and its maximum value? ;; A:: 1 sign, 5 exponent, 10 mantissa; max 65504.
- Q:: What is TF32? ;; A:: A tensor-core compute mode with FP32's 8-bit exponent and a 10-bit mantissa; data is stored as FP32.
- Q:: Maximum value of OCP FP8 E4M3? ;; A:: 448.
- Q:: What do you accumulate INT8 products in, and why? ;; A:: INT32, because sums of many 16-bit products would overflow narrower types.
- Q:: Why accumulate BF16 matmuls in FP32? ;; A:: Summing thousands of products in BF16 loses small contributions (7-bit mantissa); FP32 accumulation keeps the error bounded.

## You can now…
- [ ] TODO

## References
TODO
