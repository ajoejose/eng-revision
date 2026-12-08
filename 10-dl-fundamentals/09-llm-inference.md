---
title: "LLM inference"
tier: core
crash: 72h
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# LLM inference

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** prefill (compute-bound) vs decode (memory-bound at small batch), KV cache size, batching, speculative decoding

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Inference has two phases. **Prefill** processes the whole prompt in parallel: large GEMMs, **compute-bound**. **Decode** generates one token at a time: small GEMVs, **memory-bound** at small batch.
- The **KV cache** stores keys and values of past tokens; it grows with batch × context and often limits batch size more than the weights do.
- Throughput comes from **batching**: continuous batching admits and retires requests every step, so the GPU stays busy.
- Latency metrics: **TTFT** (time to first token, set by prefill) and **TPOT / inter-token latency** (set by decode).
- Main levers: quantised weights and KV, GQA/MQA, paged KV memory, speculative decoding (a small draft model proposes tokens, the big model verifies them in one pass).

**Must-know numbers and formulas**
- Decode time per token ≈ weight bytes per device ÷ memory bandwidth (+ KV reads).
- KV per token = 2 × layers × kv_heads × head_dim × bytes (Llama-3-70B BF16 ≈ 320 KB).
- Inference FLOPs ≈ 2 × parameters per token.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Why is decode memory-bound?* — Each step reads every weight once to produce one token per sequence: about 1 FLOP per byte at batch 1, far below a GPU's ridge point. Batching raises the ratio.
2. *What limits batch size in serving?* — Usually KV cache memory: it grows with batch × context length × layers. Paged allocation, KV quantisation and GQA all increase the batch that fits.
3. *How does speculative decoding speed things up without changing outputs?* — A cheap draft proposes k tokens; the target model scores all of them in one parallel pass and accepts the longest prefix consistent with its own distribution, so several tokens can come out of one memory-bound step.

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
- Q:: Prefill vs decode: which is compute-bound? ;; A:: Prefill is compute-bound; decode is memory-bound at small batch.
- Q:: Formula for KV cache bytes per token? ;; A:: 2 × layers × kv_heads × head_dim × bytes per element.
- Q:: What is TTFT? ;; A:: Time to first token: queueing plus prefill time.
- Q:: What is continuous batching? ;; A:: Scheduling at the granularity of decode steps: finished sequences leave and new ones join every step instead of waiting for the whole batch.
- Q:: What does paged attention solve? ;; A:: KV cache fragmentation: it stores KV in fixed-size blocks with a block table, like virtual memory, so memory isn't reserved for the maximum length.
- Q:: Approximate decode speed of a 70B BF16 model on one 3.35 TB/s device, ignoring fit? ;; A:: 140 GB ÷ 3.35 TB/s ≈ 42 ms per token ≈ 24 tokens/s.

## You can now…
- [ ] TODO

## References
TODO
