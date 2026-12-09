---
title: "Quantisation"
tier: core
crash: 1w
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Quantisation

> **Prereqs:** [number formats](06-number-formats.md), [numerics](../01-foundations/08-numerics.md) · **Home of:** quantisation methods · **Used by:** [quantised kernels](../15-kernels-hpc/10-quantized-kernels.md), [quantisation lowering](../14-mlir-ml-compilers/14-quantization-lowering.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Quantisation maps real values to low-bit integers: **real = scale × (q − zero_point)**.
- **Symmetric** (zero point 0) is simpler for weights; **asymmetric** fits skewed ranges such as post-ReLU activations.
- Granularity: **per-tensor**, **per-channel** (standard for weights), **per-group** (blocks of e.g. 32–128 values, common for LLM int4).
- **PTQ** calibrates after training (fast); **QAT** simulates quantisation during training (better accuracy at low bits).
- LLM methods: **GPTQ** (error-compensating rounding), **AWQ** (protect salient channels), **SmoothQuant** (move activation outliers into weights).

**Must-know numbers and formulas**
- int8 symmetric: scale = max|x| / 127.
- Requantise accumulators: q_out = round(acc × (s_a·s_w / s_out)) + z_out.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Symmetric vs asymmetric quantisation?* — Symmetric uses zero point 0 and a range of ±max (simpler math, good for weights); asymmetric adds a zero point to cover ranges like [0, 6] fully (better for activations).
2. *Why per-channel scales for weights?* — Output channels can have very different ranges; one scale per channel keeps precision for small-range channels.
3. *What problem does SmoothQuant solve?* — Activation outliers make int8 activations inaccurate; it scales them down per channel and scales weights up equivalently, so both quantise well.

</details>
<!-- p0:end -->

---

## Why it exists

Quantisation stores weights and activations in low-bit integers (or low-bit floats) to cut memory, bandwidth and energy, and to use fast integer hardware. It's how models fit on phones and laptops and how LLM decode gets faster. NPUs like XDNA are built around it, so it shapes almost every part of an NPU compiler: graph rewrites, kernels, calibration flows and accuracy debugging.

## Mental model

Representing a range of real numbers on a ruler with only 256 marks. You choose where the ruler starts and ends (scale and zero point). A ruler stretched to cover rare extreme values (outliers) has coarse marks for the common values; choosing the range well is most of the craft.

```
 real value r  ↔  integer q
   r = s · (q − z)            s: scale (step size), z: zero point
   q = clamp(round(r / s) + z, qmin, qmax)
 symmetric int8: z = 0, q ∈ [−127, 127], s = max|r| / 127
```

**Where the analogy breaks:** different parts of a tensor (channels, groups) can each have their own ruler, and some methods change the model's weights to make them easier to quantise.

## Core concepts

### 1. Affine quantisation
real = scale × (q − zero_point). **Symmetric** (z = 0) suits weights and keeps math simple; **asymmetric** (z ≠ 0) uses the full range for skewed data like post-ReLU activations.

### 2. Granularity
- **Per-tensor:** one scale; simplest, least accurate.
- **Per-channel** (per output channel for weights): standard for int8 weights.
- **Per-group/block** (e.g. 32–128 values): standard for int4 LLM weights; block-scaled formats bake this into hardware.
- **Dynamic per-token** activation scales: computed at runtime for LLM activations.

### 3. Calibration and PTQ
Post-training quantisation runs representative data to pick ranges (min/max, percentile, MSE- or entropy-minimising). Fast; accuracy can drop at low bits or with outliers.

### 4. QAT
Quantisation-aware training inserts fake-quantise ops in training (straight-through estimator for gradients), letting weights adapt. Best accuracy at low bits; needs training.

### 5. LLM-specific methods
- **GPTQ:** quantises weights column by column, updating remaining weights to compensate for error (second-order information).
- **AWQ:** protects the most important weight channels (by activation magnitude) with scaling before quantising.
- **SmoothQuant:** moves activation outliers into weights via per-channel scaling so both quantise to int8 well.
- **Weight-only** (W4A16, W8A16) vs **weight+activation** (W8A8, FP8): the former speeds memory-bound decode; the latter speeds compute.

### 6. Integer arithmetic
int8 × int8 products accumulate in int32; outputs are requantised with a combined scale (implemented as a fixed-point multiplier and shift on integer hardware) or dequantised to float.

### Running example
Quantising one 4096 × 4096 weight of the GEMM thread to int8 per-channel: 4096 scales (one per output channel), 16 MB → 16 MB of int8 + 16 KB scales instead of 32 MB BF16. To int4 with group size 128: 8 MB of weights + 4096 × 32 scales (≈256 KB in FP16).

### 🔬 P2: Accuracy engineering
Per-layer sensitivity analysis and mixed precision, outlier channels, KV-cache quantisation, quantising attention softmax inputs, and bias correction.

## In my work

Prompts:
- Which granularities and schemes does a typical NPU flow support for int8 and int4, and how do they map onto kernel layouts?
- Describe how you'd debug an accuracy drop after quantising a model for an NPU (layer-by-layer comparison).

## Across the industry

| | PyTorch (torchao, PT2E) | ONNX (QDQ) | TensorRT / ModelOpt | AMD Quark / Ryzen AI tools | llama.cpp |
|---|---|---|---|---|---|
| Main formats | int8, int4, FP8 | int8 (QDQ), int4 | int8, FP8, FP4 | Ryzen AI NPU: CNN int8 or bf16, transformers bf16, LLMs int4 or bf16 | many k-quants (2–8 bit) |
| Methods | PTQ, QAT, GPTQ-style | PTQ via tooling | PTQ, QAT, AWQ | ONNX-to-ONNX PTQ with calibration (Quark for PyTorch adds QAT) | block quantisation |

## Gotchas

- **Calibrating on unrepresentative data.**
- **Per-tensor scales for weights with wide per-channel ranges.**
- **Ignoring activation outliers** in LLMs (SmoothQuant exists for this).
- **Testing accuracy on one metric** only; check task metrics and layer outputs.

## Recall
- Q:: Quantisation formula? ;; A:: real = scale × (q − zero_point).
- Q:: PTQ vs QAT? ;; A:: Post-training calibration vs training with simulated quantisation.
- Q:: What do you accumulate int8 products in? ;; A:: int32.
- Q:: What is requantisation? ;; A:: Rescaling an int32 accumulator to the output's int8 scale and zero point.
- Q:: What does weight-only int4 (W4A16) mean? ;; A:: Weights stored in int4 and dequantised on the fly; activations stay 16-bit.

## You can now…
- [ ] Write the affine quantisation formulas and compute a symmetric int8 scale.
- [ ] Choose granularity for weights and activations.
- [ ] Explain PTQ vs QAT and GPTQ, AWQ and SmoothQuant.
- [ ] Estimate memory for int8 and int4 weights including scales.

## References
- B. Jacob et al., *Quantization and Training of Neural Networks for Efficient Integer-Arithmetic-Only Inference*, CVPR 2018.
- E. Frantar et al., *GPTQ*, ICLR 2023; J. Lin et al., *AWQ*, MLSys 2024; G. Xiao et al., *SmoothQuant*, ICML 2023.
- A. Gholami et al., *A Survey of Quantization Methods for Efficient Neural Network Inference*, 2021.
