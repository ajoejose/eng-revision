---
title: "Transformers"
tier: core
crash: 72h
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Transformers

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** attention, MHA/GQA/MQA/MLA, positional encodings, FFN, KV cache origin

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
- Q:: Write the attention formula. ;; A:: softmax(QKᵀ / √d_k) V.
- Q:: What does the causal mask do? ;; A:: Sets scores for future positions to −∞ so each token attends only to itself and earlier tokens.
- Q:: What is stored in the KV cache and why? ;; A:: The key and value vectors of all previous tokens in every layer, so decoding a new token needs only its own Q, K, V instead of recomputing history.
- Q:: MHA vs MQA vs GQA? ;; A:: MHA: separate K/V per query head. MQA: one shared K/V head. GQA: one K/V head per group of query heads.
- Q:: What does RoPE do? ;; A:: Rotates query and key vectors by a position-dependent angle so their dot product depends on relative position.
- Q:: Pre-norm vs post-norm? ;; A:: Pre-norm normalises the input of each sub-block (x + f(norm(x))), which trains more stably for deep models; post-norm normalises after the residual add.

## You can now…
- [ ] TODO

## References
TODO
