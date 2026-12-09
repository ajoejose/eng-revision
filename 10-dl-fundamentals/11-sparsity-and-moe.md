---
title: "Sparsity and mixture of experts"
tier: brief
crash: 4w
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Sparsity and mixture of experts

> **Prereqs:** [transformers](04-transformers.md), [distributed and collectives](12-distributed-and-collectives.md) · **Home of:** sparsity and mixture of experts · **Used by:** [LLM serving systems](10-llm-serving-systems.md), [scale-up and scale-out](../11-accelerators/08-scale-up-and-scale-out.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- **Unstructured** sparsity (any zeros) is hard to speed up on hardware; **structured** sparsity (e.g. 2:4 — 2 non-zeros per 4) is supported by tensor cores for ~2× math.
- **Mixture of experts (MoE)**: a router sends each token to k of many expert FFNs, so parameters grow without proportional compute.
- MoE costs: all experts' weights must be stored and loaded; load balancing matters; **expert parallelism** spreads experts across devices with all-to-all communication.
- Activation sparsity (e.g. after ReLU) can be exploited in some kernels and accelerators.
- Sparsity helps only if the kernel or hardware skips the work and the indexing overhead is small.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Why doesn't unstructured sparsity usually speed things up?* — Irregular zeros need index data and irregular memory access, which GPUs and matrix units handle poorly; speed-ups need high sparsity or special hardware.
2. *How does MoE change compute vs parameters?* — Each token uses only k experts, so FLOPs per token stay small while total parameters (and memory) are large.
3. *What communication does expert parallelism need?* — All-to-all: tokens are sent to the devices hosting their chosen experts and results come back.

</details>
<!-- p0:end -->

---

<!-- brief page: keep the 2-minute box plus short, complete basics. Drop sections that don't apply. -->

## Why it exists
Most large models now use mixture-of-experts (MoE) layers, and weight sparsity is a standing promise of "free" speed. Both change the compute/memory balance: MoE adds parameters without adding FLOPs per token; sparsity removes FLOPs but adds indexing. Hardware and kernels decide whether either actually helps.

## Mental model
```
dense FFN:  every token → one big FFN
MoE layer:  token → router (top-k of E experts) → k small FFNs → weighted sum
            params ∝ E,  FLOPs per token ∝ k
sparsity:   skip zero weights/activations — only useful if hardware skips them cheaply
```

## Core concepts
- **Unstructured sparsity**: arbitrary zeros (pruning to 90%); needs sparse formats (CSR) and is rarely faster on dense hardware except at very high sparsity.
- **Structured sparsity**: patterns hardware can exploit: **2:4** (2 non-zeros in every 4, NVIDIA Ampere+ sparse tensor cores, ~2× math, metadata per group), block sparsity, channel pruning (just a smaller dense model).
- **Activation sparsity**: ReLU outputs many zeros; some accelerators and kernels skip them (less common with GELU/SiLU models).
- **MoE**:
  - Router: softmax/sigmoid over expert logits, pick top-k (k = 1–8), renormalise weights.
  - Load balancing: auxiliary loss or bias-based balancing; capacity factor caps tokens per expert (overflow dropped or rerouted).
  - Examples: Mixtral 8×7B (8 experts, top-2), DeepSeek-V3 (many fine-grained routed experts + shared experts), Qwen/Llama MoE variants.
  - Inference: all experts' weights must sit in memory; per-token compute is small; at small batch, each expert sees few tokens, so MoE decode is strongly bandwidth-bound.
- **Expert parallelism**: experts spread over devices; tokens move with **all-to-all** (dispatch, then combine) every MoE layer; overlapping it with compute is a key optimisation.
- **Kernels**: grouped GEMM (many small GEMMs of different sizes in one launch), token permutation/sorting by expert, fused gating.

## In my work
On a client NPU, MoE models are limited by memory capacity and bandwidth rather than TOPS: expert weights may not fit, and each token touches different experts, which defeats weight reuse in tile memory. Structured sparsity support (e.g. sparse vector types on AIE-ML intrinsics) helps only when the compiler and quantisation flow produce the pattern.

## Across the industry
| Technique | Support |
|---|---|
| 2:4 sparsity | NVIDIA sparse tensor cores (Ampere → Blackwell), AMD MI300 sparse matrix ops |
| MoE serving | vLLM, SGLang, TensorRT-LLM with expert parallelism, DeepEP all-to-all kernels |
| Grouped GEMM | CUTLASS, Triton, hipBLASLt |

## Gotchas
- Sparse speedups quoted for peak math ignore memory and metadata overhead.
- MoE "active parameters" understates memory needs: memory follows total parameters.
- Routing imbalance makes one device the straggler for the whole step.

## Recall
- Q:: What is 2:4 sparsity? ;; A:: In every group of 4 values at most 2 are non-zero, supported by NVIDIA sparse tensor cores.
- Q:: What does an MoE router do? ;; A:: Chooses the top-k experts for each token.
- Q:: Why is load balancing important in MoE? ;; A:: Overloaded experts become bottlenecks and dropped tokens hurt quality.
- Q:: Memory cost of MoE? ;; A:: All experts' weights must be held.
- Q:: Expert parallelism communication pattern? ;; A:: All-to-all.

## You can now…
- [ ] Compare unstructured, structured and 2:4 sparsity
- [ ] Explain MoE routing, load balancing and capacity
- [ ] Explain expert parallelism and why MoE decode is bandwidth-bound

## References
- Fedus et al., Switch Transformers (2021)
- Jiang et al., Mixtral of Experts (2024)
- DeepSeek-V3 technical report (2024)
- Mishra et al., Accelerating Sparse Deep Neural Networks (NVIDIA 2:4, 2021)
