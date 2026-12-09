---
title: "LLM inference"
tier: core
crash: 72h
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# LLM inference

> **Prereqs:** [transformers](04-transformers.md), [roofline](../02-computer-architecture/10-performance-models.md), [quantisation](07-quantization.md) · **Home of:** LLM inference behaviour · **Used by:** [LLM serving systems](10-llm-serving-systems.md), [napkin math](../00-crash/napkin-math.md)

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

LLM inference is the largest ML workload in industry and the focus of most current hardware and software work. Its behaviour is unusual: one phase is compute-bound, the other memory-bound, and a growing KV cache controls how many users you can serve. Most design-round questions ("serve a 70B model", "why is decode slow on this NPU?") start here.

## Mental model

Reading a long letter, then writing a reply word by word. Reading (prefill) happens all at once and is limited by how fast you think. Writing (decode) means re-reading all your notes for every single word you write, so it's limited by how fast you can flip through notes (memory bandwidth), not by thinking.

```
 prompt (n tokens) ─► PREFILL: big GEMMs over all n tokens, build KV cache  ─► first token
                      compute-bound                                         (TTFT)
 then repeat:        DECODE: 1 token per sequence, read ALL weights + KV cache ─► next token
                      memory-bound at small batch                             (TPOT)
```

**Where the analogy breaks:** serving systems decode many sequences at once, so one sweep through the weights serves a whole batch, which is the main way to raise efficiency.

## Core concepts

### 1. Prefill
Processes all prompt tokens in parallel: projection and FFN GEMMs with M = n tokens; attention over n² pairs. High arithmetic intensity → compute-bound. Sets **time to first token (TTFT)**.

### 2. Decode
Generates one token per sequence per step. With batch B, projections become GEMMs with M = B (tiny), so each step reads all weights once for B tokens: AI ≈ B FLOP/B (BF16). At small B it's far below the ridge (~300 on H100) → memory-bound. Attention in decode reads the whole KV cache per token and stays memory-bound at any batch. Sets **time per output token (TPOT)**.

### 3. The KV cache
Stores K and V for every past token, layer and KV head: bytes = 2 × layers × kv_heads × head_dim × bytes × tokens. It grows with batch × context and often limits batch size more than weights do.

### 4. Batching
Larger batches amortise weight reads (higher throughput) at the cost of per-request latency and KV memory. Continuous batching and paged KV management make large batches practical ([serving systems](10-llm-serving-systems.md)).

### 5. Speed-up levers
- **Fewer bytes:** weight quantisation (int8/int4/FP8), KV quantisation, GQA/MQA/MLA.
- **More work per byte:** batching, speculative decoding (verify several draft tokens per step).
- **Better kernels:** fused attention (FlashAttention/FlashDecoding), fused epilogues.
- **More bandwidth:** tensor parallelism across devices.

### Running example (Llama-3-8B-like, BF16, H100-class)
Weights ≈ 16 GB. Decode at batch 1: 16 GB ÷ 3.35 TB/s ≈ 4.8 ms per token → ≈ 210 tokens/s upper bound; at batch 64 the same weight read serves 64 tokens (≈ 13,000 tokens/s ignoring KV reads and compute limits). KV cache: 128 KB per token, so 64 sequences × 8k tokens ≈ 64 GB: the KV cache, not the weights, fills memory.

### 🔬 P2: Deeper inference topics
Prefill/decode interference and chunked prefill, speculative decoding variants (Medusa, EAGLE), long-context techniques (sliding windows, KV eviction), and roofline-based latency models for capacity planning.

## In my work

Prompts:
- On a laptop NPU sharing LPDDR, what are the prefill and decode bottlenecks for a 3B int4 model, and where does the NPU help most?
- How would you split work between NPU and GPU for an on-device LLM?

## Across the industry

| Metric | What it measures | Main levers |
|---|---|---|
| TTFT | prefill latency + queueing | compute, chunked prefill, prefix caching |
| TPOT / ITL | decode step time | bandwidth, quantisation, batching, speculative decoding |
| Throughput | tokens/s across users | batching, KV memory efficiency, parallelism |

## Gotchas

- **Quoting compute TOPS for decode speed.**
- **Forgetting KV cache memory** in capacity planning.
- **Assuming batch-1 latency equals throughput behaviour.**

## Recall
- Q:: Prefill vs decode: which is compute-bound? ;; A:: Prefill is compute-bound; decode is memory-bound at small batch.
- Q:: Formula for KV cache bytes per token? ;; A:: 2 × layers × kv_heads × head_dim × bytes per element.
- Q:: What is TTFT? ;; A:: Time to first token: queueing plus prefill time.
- Q:: What is continuous batching? ;; A:: Scheduling at the granularity of decode steps: finished sequences leave and new ones join every step instead of waiting for the whole batch.
- Q:: What does paged attention solve? ;; A:: KV cache fragmentation: it stores KV in fixed-size blocks with a block table, like virtual memory, so memory isn't reserved for the maximum length.
- Q:: Approximate decode speed of a 70B BF16 model on one 3.35 TB/s device, ignoring fit? ;; A:: 140 GB ÷ 3.35 TB/s ≈ 42 ms per token ≈ 24 tokens/s.

## You can now…
- [ ] Explain prefill vs decode and which resource limits each.
- [ ] Compute KV cache size and decode speed bounds.
- [ ] Explain batching's trade-offs.
- [ ] List the main levers for faster LLM inference and what each attacks.

## References
- R. Pope et al., *Efficiently Scaling Transformer Inference*, MLSys 2023.
- Y. Leviathan et al., *Fast Inference from Transformers via Speculative Decoding*, ICML 2023.
- W. Kwon et al., *PagedAttention* (vLLM), SOSP 2023.
