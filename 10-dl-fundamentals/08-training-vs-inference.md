---
title: "Training vs inference"
tier: brief
crash: 4w
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Training vs inference

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** memory for activations and optimiser state, mixed precision, why inference differs

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Training needs forward + backward + optimiser state; inference needs only the forward pass, so it uses far less memory per parameter.
- **Mixed precision** training computes in BF16/FP16 with FP32 master weights; inference often goes lower (int8, FP8, int4).
- Training is throughput-oriented with large batches; inference is often latency-bound with small batches.
- Inference allows more aggressive optimisation: constant folding, fusion, quantisation, static shapes.
- Memory per parameter: ~16 bytes for mixed-precision Adam training vs 2 bytes (BF16) or less for inference.

**Must-know numbers and formulas**
- Mixed-precision Adam ≈ 16 B/param (2 weights + 2 grads + 4 master + 8 moments).

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Why is inference easier to optimise than training?* — No backward pass or optimiser state, weights are fixed (so they can be pre-quantised and pre-laid-out), and graphs are often static.
2. *How much memory does training a 7B model with Adam need?* — About 16 bytes × 7e9 ≈ 112 GB before activations, so it's sharded across GPUs.
3. *What is mixed precision training?* — Forward and backward in BF16/FP16 for speed, with FP32 master weights and accumulation for accuracy.

</details>
<!-- p0:end -->

---

<!-- brief page: keep the 2-minute box plus short, complete basics. Drop sections that don't apply. -->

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
- Q:: Bytes per parameter for BF16 inference weights? ;; A:: 2.
- Q:: Why keep FP32 master weights? ;; A:: Small updates would be lost if added to BF16 weights directly.
- Q:: Training batch vs inference batch? ;; A:: Large for throughput vs often small for latency.
- Q:: Which phase uses activation checkpointing? ;; A:: Training.
- Q:: Typical inference precisions? ;; A:: BF16, FP8, int8, int4.

## You can now…
- [ ] TODO

## References
TODO
