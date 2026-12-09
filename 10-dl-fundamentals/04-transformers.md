---
title: "Transformers"
tier: core
crash: 72h
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Transformers

> **Prereqs:** [layers and ops](02-layers-and-ops.md), [linear algebra](../01-foundations/06-linear-algebra-and-calculus.md), [how networks learn](01-how-networks-learn.md) · **Home of:** transformer architecture · **Used by:** [LLM inference](09-llm-inference.md), [FlashAttention](../15-kernels-hpc/09-attention-and-flashattention.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- A transformer layer = **self-attention** + **feed-forward network (FFN)**, each wrapped in a residual connection and a normalisation (pre-norm in modern LLMs).
- Attention(Q, K, V) = softmax(QKᵀ / √d_k) V. Scaling by √d_k keeps the dot products from growing with dimension and saturating the softmax.
- **Multi-head** attention splits d into h heads. **MQA** shares one K/V head across all query heads; **GQA** shares each K/V head across a group; **MLA** compresses K/V into a small latent. All shrink the KV cache.
- Decoder LLMs use a **causal mask** and cache past K and V (the **KV cache**) so each new token attends to history without recomputing it.
- Position comes from encodings such as **RoPE** (rotates Q and K by position); the FFN is usually 4·d wide, or a gated SwiGLU.

**Must-know numbers and formulas**
- Parameters per layer ≈ 12·d² (4d² attention + 8d² FFN at 4× width).
- Attention score + weighted-sum FLOPs per layer ≈ 4·n²·d for sequence length n (quadratic in n).
- KV cache per token = 2 × layers × kv_heads × head_dim × bytes.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Why divide by √d_k?* — Dot products of random vectors have variance ∝ d_k; without scaling, large logits push softmax into saturation with tiny gradients.
2. *Why do GQA and MQA exist?* — Decode is memory-bound on reading the KV cache. Sharing K/V heads cuts KV cache size and bandwidth by h / kv_heads with small quality loss.
3. *How do attention and FFN costs scale with sequence length?* — FFN and projections are linear in n (≈ 2 × params FLOPs per token); attention scores are quadratic in n, so they dominate at long context.

</details>
<!-- p0:end -->

---

## Why it exists

Transformers power LLMs and most modern vision and speech models, so most ML compiler and kernel work today is about running transformer layers fast. You need to know exactly which operations a layer contains, their shapes and costs, and which parts become bottlenecks in prefill vs decode.

## Mental model

A meeting where every word (token) looks at every earlier word to decide what matters to it (attention), then thinks on its own about what it gathered (feed-forward network). Each layer repeats: gather context, then process individually. The KV cache is the meeting minutes: earlier words' keys and values are written down once, so new words don't make everyone repeat themselves.

```
 x ─► RMSNorm ─► Q,K,V projections ─► attention: softmax(QKᵀ/√d)·V ─► out proj ─► + x  (residual)
   ─► RMSNorm ─► FFN: W_down( act(W_gate·x) ⊙ (W_up·x) )  ─────────────────────► + x  (residual)
 (pre-norm decoder block; repeated L times; causal mask in attention)
```

**Where the analogy breaks:** attention uses many heads in parallel, each looking for different kinds of relationships, and heads may share keys and values (GQA).

## Core concepts

### 1. Self-attention
For each token, project to query, key and value vectors. Scores = QKᵀ/√d_k (scaled so their variance doesn't grow with dimension); a causal mask hides future tokens; softmax turns scores into weights; output = weights·V. Cost grows with n² in sequence length.

### 2. Multi-head attention and its variants
Split the model dimension into h heads of size d_k = d/h, run attention per head, concatenate, project. **MQA** shares one K/V head across all query heads; **GQA** shares each K/V head across a group; **MLA** compresses K/V into a small latent vector. All three shrink the KV cache and the memory traffic of decode.

### 3. Feed-forward network
Two (or three, with gating) linear layers per token with a nonlinearity: classic FFN with width 4d and GELU, or **SwiGLU** with gate and up projections (width often ≈ 8d/3 or larger). The FFN holds about two-thirds of a layer's parameters.

### 4. Residuals and normalisation
Each sub-block adds its output to its input (residual) and normalises its input first (pre-norm with LayerNorm or RMSNorm), which keeps deep stacks trainable.

### 5. Positions
Attention is order-agnostic, so positions are injected: **RoPE** rotates Q and K by position-dependent angles (relative positions emerge in the dot product); older models used learned or sinusoidal embeddings; ALiBi adds a distance-based bias.

### 6. Costs per layer
- Parameters ≈ 12·d² for classic MHA + 4× FFN (fewer for GQA attention, different for SwiGLU widths).
- FLOPs per token for projections and FFN ≈ 2 × parameters.
- Attention score/value FLOPs ≈ 4·n·d per token (4·n²·d per sequence), dominant at long context.
- KV cache per token = 2 × layers × kv_heads × head_dim × bytes.

### Running example (Llama-3-8B-like)
d = 4096, 32 layers, 32 query heads, 8 KV heads (head_dim 128), SwiGLU width 14336. Each projection is a GEMM of the GEMM thread's shape class (4096 × 4096 for Q and O, 4096 × 1024 for K and V with GQA, 4096 × 14336 for FFN). KV cache: 2 × 32 × 8 × 128 × 2 B = 128 KB per token in BF16; GQA makes it 4× smaller than full MHA.

### 🔬 P2: Architecture variants
Mixture-of-experts FFNs, sliding-window and sparse attention, linear-attention and state-space models (Mamba) that avoid n² cost, multi-token prediction, and encoder–decoder vs decoder-only designs.

## In my work

Prompts:
- Which transformer ops map onto AIE matrix units and which onto vector units, and which ones are likely bottlenecks on an NPU?
- How does GQA change the data-movement plan for attention on a spatial array?

## Across the industry

| Model family | Attention | FFN | Positions |
|---|---|---|---|
| GPT-2 / BERT era | MHA | GELU, 4× | learned |
| Llama 2/3 | MHA → GQA | SwiGLU | RoPE |
| DeepSeek-V2/V3 | MLA | MoE | RoPE (decoupled) |
| Mixtral | GQA | MoE (top-2) | RoPE |

## Gotchas

- **Forgetting the causal mask** in custom kernels.
- **Assuming 4× FFN** when the model uses SwiGLU with another width.
- **Ignoring GQA** when sizing the KV cache.

## Recall
- Q:: Write the attention formula. ;; A:: softmax(QKᵀ / √d_k) V.
- Q:: What does the causal mask do? ;; A:: Sets scores for future positions to −∞ so each token attends only to itself and earlier tokens.
- Q:: What is stored in the KV cache and why? ;; A:: The key and value vectors of all previous tokens in every layer, so decoding a new token needs only its own Q, K, V instead of recomputing history.
- Q:: MHA vs MQA vs GQA? ;; A:: MHA: separate K/V per query head. MQA: one shared K/V head. GQA: one K/V head per group of query heads.
- Q:: What does RoPE do? ;; A:: Rotates query and key vectors by a position-dependent angle so their dot product depends on relative position.
- Q:: Pre-norm vs post-norm? ;; A:: Pre-norm normalises the input of each sub-block (x + f(norm(x))), which trains more stably for deep models; post-norm normalises after the residual add.

## You can now…
- [ ] Draw a pre-norm decoder block and name every op.
- [ ] Explain attention with scaling and masking.
- [ ] Explain MHA, MQA, GQA and MLA and their effect on the KV cache.
- [ ] Compute parameters, FLOPs per token and KV cache per token for a given config.

## References
- A. Vaswani et al., *Attention Is All You Need*, NeurIPS 2017.
- H. Touvron et al., *Llama 2*; Meta, *The Llama 3 Herd of Models*, 2024.
- J. Ainslie et al., *GQA: Training Generalized Multi-Query Transformer Models*, 2023.
