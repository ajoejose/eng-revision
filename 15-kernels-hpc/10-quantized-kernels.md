---
title: "Quantised kernels"
tier: core
crash: 1w
roles: [kernel]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Quantised kernels

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** int8/int4 GEMM, zero points, accumulation width, W4A16, block-scaled GEMM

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
- Q:: What does W4A16 mean? ;; A:: 4-bit weights, 16-bit activations.
- Q:: Where is requantisation done? ;; A:: In the GEMM epilogue.
- Q:: What is a Marlin kernel? ;; A:: A fast mixed-precision int4-weight × FP16-activation GEMM for GPUs.
- Q:: What do block-scaled formats add to a kernel? ;; A:: Per-block scale multiplies inside the dot products.
- Q:: How do you validate a quantised kernel? ;; A:: Compare with a float reference using tolerances, per layer.

## You can now…
- [ ] TODO

## References
TODO
