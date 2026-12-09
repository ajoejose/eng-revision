---
title: "Number formats"
tier: core
crash: 72h
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Number formats

> **Prereqs:** [numerics and floating point](../01-foundations/08-numerics.md), [number systems](../01-foundations/01-number-systems.md) · **Home of:** ML number formats · **Used by:** [quantisation](07-quantization.md), [quantised kernels](../15-kernels-hpc/10-quantized-kernels.md)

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
- MXFP8/6/4: E8M0 scale per 32 values; NVFP4: E4M3 scale per 16 values plus an FP32 per-tensor scale (NVIDIA).
- INT8: −128…127, accumulate in INT32.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *BF16 or FP16 for training, and why?* — BF16: same exponent range as FP32, so gradients rarely overflow or underflow and no loss scaling is needed. FP16 needs loss scaling because of its small range.
2. *Why two FP8 formats?* — Forward tensors need precision (E4M3); gradients need range (E5M2). One format can't serve both well at 8 bits.
3. *What problem does block scaling (MX, NVFP4) solve?* — At 4–8 bits a single per-tensor scale can't cover outliers and small values together. A shared scale per small block adapts range locally with little storage overhead.

</details>
<!-- p0:end -->

---

## Why it exists

The data type sets how many bytes each value costs to store and move and how fast hardware can compute on it. Halving the bits roughly halves memory traffic and can double or quadruple matrix-unit throughput. ML has driven a stream of new formats (BF16, FP8, block-scaled FP4), and choosing, converting and accumulating them correctly is everyday work for compiler and kernel engineers.

## Mental model

Choosing a ruler. Exponent bits decide how long the ruler is (range); mantissa bits decide how fine the markings are (precision). A short, finely marked ruler (FP16) measures small things accurately but can't measure large ones; a long, coarsely marked ruler (BF16) measures almost anything, roughly. Block scaling gives each small group of numbers its own zoom level.

```
 format      sign exp mant   max          notes
 FP32         1    8   23    3.4e38       reference
 TF32         1    8   10    3.4e38       tensor-core compute mode, stored as FP32
 FP16         1    5   10    65504        needs loss scaling for training
 BF16         1    8    7    3.4e38       FP32 range, ~3 significant digits
 FP8 E4M3     1    4    3    448 (OCP)    weights/activations
 FP8 E5M2     1    5    2    57344        gradients
 FP4 E2M1     1    2    1    6            used with block scales (MXFP4, NVFP4)
 INT8         integer        −128…127     accumulate in INT32
```

**Where the analogy breaks:** floats aren't evenly spaced; precision is relative to magnitude, which is why scaling matters so much at low bit widths.

## Core concepts

### 1. Range vs precision
Exponent bits give dynamic range; mantissa bits give relative precision (unit roundoff 2⁻ᵐ⁻¹ for m mantissa bits). BF16 kept FP32's 8-bit exponent so FP32 values convert without overflow, which made it the default training format.

### 2. FP8 variants
**E4M3** (more precision) for forward tensors, **E5M2** (more range) for gradients. The OCP standard and AMD's FNUZ variants differ in special values (NaN/Inf encoding, negative zero) and therefore exact ranges; conversions between them must be handled explicitly. FP8 is used with per-tensor or per-block scaling factors.

### 3. Block-scaled formats
**MX formats** (OCP Microscaling): blocks of 32 elements share an 8-bit power-of-two scale (E8M0), with elements in FP8, FP6, FP4 or INT8. **NVFP4**: FP4 elements with an E4M3 scale per 16 elements (plus an FP32 per-tensor scale). Scales adapt range locally so 4-bit values stay usable.

### 4. Integer formats
INT8 and INT4 with scales and zero points ([quantisation](07-quantization.md)); products accumulate in INT32. Integer math is the native fast path on most NPUs, including XDNA.

### 5. Accumulation precision
Inputs can be low precision, but sums of many products need wider accumulators: FP32 for FP16/BF16/FP8 matmuls, INT32 for INT8. Low-precision accumulation (e.g. FP8 accumulation with limited bits on some hardware) needs periodic promotion to FP32.

### 6. Timeline
FP32 (training standard) → FP16 mixed precision (Volta, 2017) → BF16 (TPUs, then Ampere) and TF32 (Ampere) → FP8 (Hopper/MI300, 2022–23) → FP4/MX block-scaled (Blackwell, MI350 and AIE-ML v2, 2024–25).

### Running example
The 4096³ GEMM: BF16 inputs = 64 MB, FP8 = 32 MB, FP4 with block scales ≈ 16 MB plus scales. If hardware doubles throughput per halving of bits, FP8 can be ≈2× and FP4 ≈4× BF16 speed, while accumulation stays in FP32.

### 🔬 P2: Format engineering
Stochastic rounding for low-precision training, scale selection (amax history, delayed scaling), subnormal handling on accelerators, and format conversion costs inside kernels.

## In my work

Prompts:
- AIE-ML supports int4/int8/int16 and bf16 (FP32 accumulation); AIE-ML v2 adds FP8, FP16 and MX types. How should a compiler handle a model in FP8 on first-generation AIE-ML?
- How would a compiler choose between BF16 and INT8 paths for a layer on an NPU?

## Across the industry

| Hardware | BF16 | FP8 | FP4 / MX | INT8 |
|---|---|---|---|---|
| NVIDIA Hopper | yes | yes | — | yes |
| NVIDIA Blackwell | yes | yes | yes (FP4, MXFP4, NVFP4) | yes |
| AMD MI300 | yes | yes (FNUZ) | — | yes |
| Google TPU v5p | yes | listed at the BF16 rate | — | yes |
| AMD AIE-ML / XDNA | yes | AIE-ML v2 only | AIE-ML v2 (mx4/mx6/mx9) | yes |

## Gotchas

- **Assuming TF32 is a storage format.**
- **Mixing OCP and FNUZ FP8** without conversion.
- **Accumulating in low precision.**
- **Comparing TOPS across formats** as if equal work.

## Recall
- Q:: Bit layout of BF16? ;; A:: 1 sign, 8 exponent, 7 mantissa bits.
- Q:: Bit layout of FP16 and its maximum value? ;; A:: 1 sign, 5 exponent, 10 mantissa; max 65504.
- Q:: What is TF32? ;; A:: A tensor-core compute mode with FP32's 8-bit exponent and a 10-bit mantissa; data is stored as FP32.
- Q:: Maximum value of OCP FP8 E4M3? ;; A:: 448.
- Q:: What do you accumulate INT8 products in, and why? ;; A:: INT32, because sums of many 16-bit products would overflow narrower types.
- Q:: Why accumulate BF16 matmuls in FP32? ;; A:: Summing thousands of products in BF16 loses small contributions (7-bit mantissa); FP32 accumulation keeps the error bounded.

## You can now…
- [ ] Give the bit layouts and ranges of FP32, TF32, FP16, BF16, FP8, FP4 and INT8.
- [ ] Explain range vs precision and why BF16 became the training default.
- [ ] Explain FP8 variants and block-scaled formats.
- [ ] Explain why accumulation uses wider types.

## References
- P. Micikevicius et al., *FP8 Formats for Deep Learning*, 2022.
- OCP, *Microscaling Formats (MX) Specification v1.0*, 2023.
- NVIDIA Transformer Engine documentation (FP8 scaling).
