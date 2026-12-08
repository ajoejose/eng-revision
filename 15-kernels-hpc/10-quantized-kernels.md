---
title: "Quantised kernels"
tier: core
crash: 1w
roles: [kernel]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Quantised kernels

> **Prereqs:** [quantisation](../10-dl-fundamentals/07-quantization.md), [number formats](../10-dl-fundamentals/06-number-formats.md), [vectorisation and registers](03-vectorization-and-registers.md) · **Home of:** integer and low-bit GEMM kernels · **Used by:** [lowering quantised models](../14-mlir-ml-compilers/14-quantization-lowering.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- int8 GEMM: int8 inputs, **int32 accumulation**, then requantise to int8 (or dequantise to float) in the epilogue.
- Zero points add correction terms: Σ(a − z_a)(w − z_w) expands into products of row and column sums, precomputable for weights.
- **Weight-only** quantisation (W4A16, W8A16) dequantises weights on the fly in the kernel: memory-bound decode gets faster because fewer bytes are read (Marlin-style kernels).
- **Block-scaled** formats (MX, NVFP4) apply a scale per block inside the matmul; hardware support varies.
- Check accuracy against a float reference per layer; watch accumulation overflow and rounding modes.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Why does W4A16 speed up decode but not prefill?* — Decode is memory-bound, so reading 4-bit instead of 16-bit weights cuts time ~4×; prefill is compute-bound and still does 16-bit math after dequantisation.
2. *How are zero points handled efficiently?* — Expand the product: the cross terms become row sums of activations and column sums of weights (precomputed), applied as a correction in the epilogue.
3. *Why accumulate int8 products in int32?* — Each product is up to 16 bits and thousands are summed; narrower accumulators would overflow.

</details>
<!-- p0:end -->

---

## Why it exists

Quantisation shrinks weights and activations to 8 or 4 bits. That only helps if the kernels actually exploit it: integer matrix units, fewer bytes moved, and fused rescaling. A careless quantised kernel can be slower than FP16 because of dequantisation overhead, zero-point handling or extra passes. NPUs like XDNA are built around int8 (and lower), so this is core NPU kernel work.

## Mental model

Shipping goods in compressed boxes. Compression only saves money if unpacking at the destination is cheap and happens right where the goods are used (in registers, inside the kernel), not in a separate warehouse step that ships everything twice.

```
 int8 A ─┐                         ┌─ scale/zero-point correction
         ├─► int8×int8 → int32 acc ─┤
 int8 W ─┘   (matrix unit)          └─► requantise (×M, shift, round, +z, clamp) ─► int8 out
                                        or dequantise to BF16/FP32
```

**Where the analogy breaks:** for compute-bound shapes the gain is faster integer math, not fewer bytes; the two cases need different kernels.

## Core concepts

### 1. int8 GEMM
Inputs int8, products accumulated in **int32** (each product fits in 16 bits, and thousands are summed). The epilogue converts the accumulator: requantise to int8 for the next layer (q = clamp(round(acc · M) + z_out), with M = s_a·s_w/s_out as a fixed-point multiplier and shift) or dequantise to floating point. Bias, activation (ReLU becomes a clamp) and per-channel scales fuse into that epilogue.

### 2. Zero points
With asymmetric quantisation, real = s·(q − z). The product expands: Σ(a − z_a)(w − z_w) = Σaw − z_w·Σa − z_a·Σw + K·z_a·z_w. Σw per output channel is constant (precomputed); Σa per row is computed once. So zero points cost a small correction in the epilogue, not extra work in the inner loop. Symmetric weights (z_w = 0) remove a term.

### 3. Weight-only quantisation (W4A16, W8A16)
For memory-bound LLM decode, the win is reading fewer weight bytes. Weights are stored as int4 with per-group scales (e.g. one scale per 128 values), loaded, dequantised to FP16/BF16 in registers, and fed to tensor cores. Decode speeds up nearly in proportion to the byte reduction (≈ 4× vs FP16 for the weight reads); prefill, being compute-bound, gains little. Marlin-style kernels arrange the int4 layout so dequantisation is a few bit operations per element.

### 4. Block-scaled formats
MX formats (one E8M0 scale per 32 values) and NVFP4 (one E4M3 scale per 16) put scales inside the dot product. Hardware with native support applies them in the matrix unit; otherwise the kernel applies them per block, which costs extra instructions.

### 5. Validation
Integer paths should be bit-exact against an integer reference. For dequantised outputs compare with a float reference using tolerances, layer by layer, and test saturation (values at ±127) and rounding mode (round-half-even vs half-away).

### Running example
GEMM 4096 × 4096 × 4096: in BF16 the inputs are 64 MB; in int8 32 MB; weight-only int4 cuts the weight matrix to 8 MB. Compute-bound at this size, so the int8 gain comes from the integer peak (typically 2× BF16 on recent GPUs and NPUs). At batch 1 (GEMV, decode), it's memory-bound and the int4 weights give the gain.

### 🔬 P2: Advanced quantised kernels
- **Activation quantisation on the fly** (dynamic per-token scales) fused into the previous kernel's epilogue.
- **Mixed-input MMA** and lookup-table dequantisation for 2–3 bit formats.
- **Outlier handling** (SmoothQuant-style scaling folded into weights; mixed-precision columns).

## In my work

XDNA and AIE-ML are int8/int4-first; most kernel work there is quantised GEMM and convolution with fused requantisation. Prompts:
- Where in an AIE kernel does requantisation happen, and how is the fixed-point multiplier and shift applied with vector instructions?
- How does per-channel scaling change the data layout of weights and scales in local memory?

## Across the industry

| | NVIDIA | AMD GPU | Intel CPU | Arm / mobile NPUs | AIE-ML / XDNA |
|---|---|---|---|---|---|
| int8 path | tensor cores (IMMA) | MFMA int8 | VNNI / AMX | dot-product instructions, NPUs | native int8 matrix ops |
| Weight-only int4 | Marlin, TensorRT-LLM | community kernels | llama.cpp, oneDNN | llama.cpp, vendor SDKs | vendor flows |
| Block-scaled FP | FP8, NVFP4/MX on Blackwell (verify) | FP8 on MI300 | — | varies | bf16 / int paths |

## Gotchas

- **Accumulating int8 products in 16 bits** overflows.
- **Separate dequantise kernel** before the GEMM doubles memory traffic; dequantise in registers.
- **Wrong rounding mode** in requantisation gives small, systematic errors that compound over layers.
- **Testing only symmetric, in-range data** misses zero-point and saturation bugs.

## Recall
- Q:: What does W4A16 mean? ;; A:: 4-bit weights, 16-bit activations.
- Q:: Where is requantisation done? ;; A:: In the GEMM epilogue.
- Q:: What is a Marlin kernel? ;; A:: A fast mixed-precision int4-weight × FP16-activation GEMM for GPUs.
- Q:: What do block-scaled formats add to a kernel? ;; A:: Per-block scale multiplies inside the dot products.
- Q:: How do you validate a quantised kernel? ;; A:: Compare with a float reference using tolerances, per layer.

## You can now…
- [ ] Write the int8 GEMM pipeline with int32 accumulation and a requantisation epilogue.
- [ ] Expand the zero-point correction terms and say which are precomputable.
- [ ] Explain why weight-only int4 speeds up decode but not prefill.
- [ ] Validate a quantised kernel correctly.

## References
- B. Jacob et al., *Quantization and Training of Neural Networks for Efficient Integer-Arithmetic-Only Inference*, CVPR 2018.
- E. Frantar et al., *Marlin: Mixed-Precision Auto-Regressive Parallel Inference on LLMs*, 2024.
- OCP Microscaling (MX) Formats specification v1.0.
