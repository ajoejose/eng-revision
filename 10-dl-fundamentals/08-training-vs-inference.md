---
title: "Training vs inference"
tier: brief
crash: 4w
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Training vs inference

> **Prereqs:** [how networks learn](01-how-networks-learn.md), [number formats](06-number-formats.md) · **Home of:** training vs inference · **Used by:** [quantisation](07-quantization.md), [LLM inference](09-llm-inference.md), [distributed and collectives](12-distributed-and-collectives.md)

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
The same model has very different hardware needs in training and in inference. Memory budgets, precision, batch sizes and allowed optimisations all change, which is why training clusters and inference accelerators (especially NPUs) look so different.

## Mental model
```
training:  forward (save activations) → loss → backward (≈2× forward FLOPs) → optimizer update
           memory = weights + grads + optimizer state + activations
inference: forward only
           memory = weights (+ KV cache for LLMs) + small working buffers
```

## Core concepts
- **FLOPs**: training ≈ 6·N·T (N params, T tokens: 2 forward + 4 backward); inference ≈ 2·N per token.
- **Memory per parameter** (mixed-precision Adam): 2 (BF16 weights) + 2 (grads) + 4 (FP32 master) + 4 + 4 (Adam m, v) = 16 bytes. A 7B model needs ~112 GB of state before activations; inference in BF16 needs 14 GB, INT4 ~3.5 GB.
- **Activations** scale with batch × sequence × layers × hidden; reduced by **activation checkpointing** (recompute in backward) and sharding.
- **Mixed precision**: BF16/FP16 compute with FP32 master weights and accumulation; FP16 needs loss scaling (BF16 doesn't); FP8 training with per-tensor/block scaling on Hopper and later.
- **Inference precision**: BF16, FP8, INT8 (PTQ), INT4 weight-only; quantisation-aware training when PTQ loses accuracy.
- **Batching**: training uses large batches for throughput; inference trades batch for latency (online serving), uses dynamic/continuous batching.
- **Inference-only optimisations**: freeze weights → constant folding, BN folding, fusion, layout pre-packing, aggressive quantisation, static shapes, dropping dropout/training branches.
- **Determinism**: training tolerates non-deterministic reductions; inference validation often wants bit-stable outputs per build.

## In my work
XDNA is an inference accelerator: weights are pre-packed into tile-friendly layouts and quantised offline, shapes are mostly static, and the whole graph is compiled ahead of time. None of the backward pass, optimizer state or gradient communication exists, which is what lets a laptop NPU fit useful models in a small power budget.

## Across the industry
| Workload | Typical hardware | Precision |
|---|---|---|
| Frontier training | H100/B200, MI300X/MI355X, TPU v5p/v6e, Trainium | BF16, FP8 |
| Datacenter inference | same GPUs, Inferentia, TPU v6e, Groq, Cerebras | FP8, INT8, FP4 |
| On-device inference | NPUs (XDNA, Hexagon, ANE, Intel NPU) | INT8, INT4, BF16 |

## Gotchas
- Quoting "model size" without saying precision and whether optimizer state is included.
- Fine-tuning (LoRA/QLoRA) sits in between: frozen quantised base + small trainable adapters.
- Inference-time dropout or BN in training mode gives wrong results after export.

## Recall
- Q:: Bytes per parameter for BF16 inference weights? ;; A:: 2.
- Q:: Why keep FP32 master weights? ;; A:: Small updates would be lost if added to BF16 weights directly.
- Q:: Training batch vs inference batch? ;; A:: Large for throughput vs often small for latency.
- Q:: Which phase uses activation checkpointing? ;; A:: Training.
- Q:: Typical inference precisions? ;; A:: BF16, FP8, int8, int4.

## You can now…
- [ ] Compute training and inference memory for a model of N parameters
- [ ] Estimate training FLOPs with 6NT
- [ ] List optimisations only possible at inference

## References
- Micikevicius et al., Mixed Precision Training (2018)
- Rajbhandari et al., ZeRO (2020)
- Kaplan et al., Scaling Laws for Neural Language Models (2020) for the 6NT estimate
