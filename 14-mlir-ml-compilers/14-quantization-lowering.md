---
title: "Lowering quantised models"
tier: brief
crash: 4w
roles: [compiler]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Lowering quantised models

> **Prereqs:** [quantisation](../10-dl-fundamentals/07-quantization.md), [rewriting and conversion](04-rewriting-and-conversion.md) · **Home of:** lowering quantised graphs · **Used by:** [quantised kernels](../15-kernels-hpc/10-quantized-kernels.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Quantised models arrive as **QDQ** patterns: quantize/dequantize ops around float ops ([10/07](../10-dl-fundamentals/07-quantization.md) has the math).
- The compiler **folds** QDQ into integer ops: int8 matmul/conv with int32 accumulation, then **requantisation** (scale, round, add zero point, clamp).
- Scales fold into fixed-point multipliers and shifts on integer hardware.
- Fusing activations (ReLU becomes a clamp) and bias into the requantisation epilogue avoids extra passes.
- Per-channel scales become vectors applied in the epilogue.

**Must-know numbers and formulas**
- Requantise: q_out = clamp(round(acc × M) + z_out), with M = s_in·s_w / s_out as fixed-point multiplier and shift.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *How does a compiler turn QDQ patterns into integer kernels?* — It matches dequantize → float op → quantize, replaces it with an integer op on the quantised inputs, accumulates in int32, and adds a requantisation epilogue with the combined scale.
2. *Why convert scales to fixed-point multipliers?* — Integer-only hardware can't multiply by floats; a 32-bit multiplier plus shift gives the same rescaling.
3. *How is ReLU fused into requantisation?* — As a clamp of the output to the zero point's lower bound.

</details>
<!-- p0:end -->

---

<!-- brief page: keep the 2-minute box plus short, complete basics. Drop sections that don't apply. -->

## Why it exists
Quantisation tools export graphs where integer tensors are wrapped in quantize/dequantize (QDQ) ops around float ops. Run literally, that does float math with extra conversions, slower than plain FP. The compiler's job is to recognise the pattern and emit true integer kernels.

## Mental model
```
x_q ─DQ─▶ x_f ┐
w_q ─DQ─▶ w_f ┴─ matmul_f ─ + bias ─ relu ─ Q ─▶ y_q
                    ⇓ fold
x_q, w_q ─ int8 matmul (int32 acc) ─ + bias_i32 ─ requant(M, shift, z_out) ─ clamp(relu) ─▶ y_q
```

## Core concepts
- **Affine quantisation**: real = s × (q − z). For matmul with zero-point inputs: acc = Σ(x_q − z_x)(w_q − z_w), computed as Σx_q·w_q minus correction terms (row/column sums × zero points), usually with symmetric weights (z_w = 0) to simplify.
- **Bias** pre-quantised to int32 with scale s_x·s_w, added to the accumulator.
- **Requantisation**: y_q = clamp(round(acc × M) + z_y, qmin, qmax), M = s_x·s_w / s_y.
- **Fixed-point M**: integer hardware writes M = M0 × 2^(−n) with M0 an int32 in [2³⁰, 2³¹) (Q31 value in [0.5, 1)), then does a rounding high multiply and shift (gemmlowp/TFLite style). NPUs often have a shift-round-saturate (SRS) instruction for exactly this.
- **Per-channel**: M becomes a vector over output channels; applied in the epilogue.
- **Activation folding**: ReLU becomes clamp(z_y, qmax); ReLU6 becomes a tighter clamp.
- **Pattern matching**: rewrite patterns match `DQ → op → Q` and replace with an integer op; ops without integer kernels stay in float between DQ and Q.
- **Mixed precision**: weight-only int4/int8 (dequantise in the kernel, compute in BF16) is the norm for LLMs.

## In my work
On AIE-ML, int8 matmuls accumulate in wide accumulator registers and the SRS step converts back to int8/int16 with shift and rounding, so the requantisation epilogue maps almost directly to hardware. The compiler must pick shifts so no overflow occurs, and verify that the folded integer pipeline matches the float reference within tolerance.

## Across the industry
| Stack | Quantised path |
|---|---|
| TFLite / LiteRT | integer kernels with fixed-point requant (gemmlowp heritage) |
| ONNX Runtime | QDQ fused to QLinear/QGemm kernels by EPs |
| TensorRT | Q/DQ placement drives INT8/FP8 kernel selection |
| MLIR | `quant` dialect types + target-specific folding |

## Gotchas
- Rounding mode (round-half-away vs to-even) must match the reference to bit-match.
- Requant before vs after bias/activation changes results; follow the graph's semantics.
- Saturation on int32 accumulators is rare but possible with large K; check bounds.

## Recall
- Q:: What does QDQ stand for? ;; A:: Quantize–dequantize.
- Q:: Accumulator type for int8 GEMM? ;; A:: int32.
- Q:: Where are bias and activation applied? ;; A:: In the requantisation epilogue.
- Q:: How are per-channel scales handled? ;; A:: As a vector of multipliers in the epilogue.
- Q:: Why fold quantisation in the compiler? ;; A:: To avoid float work and extra memory passes.

## You can now…
- [ ] Fold a QDQ pattern into an integer matmul with requant epilogue
- [ ] Compute a fixed-point multiplier and shift for a scale
- [ ] Explain per-channel scales and activation folding

## References
- Jacob et al., Quantization and Training of Neural Networks for Efficient Integer-Arithmetic-Only Inference (CVPR 2018)
- gemmlowp documentation: quantization
- ONNX Runtime documentation: quantization (QDQ format)
- MLIR quant dialect documentation
