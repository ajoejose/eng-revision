---
title: "LLM serving systems"
tier: core
crash: 1w
roles: [runtime, kernel]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# LLM serving systems

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** continuous batching, paged attention, chunked prefill, prefix caching, prefill/decode disaggregation; vLLM, SGLang, TensorRT-LLM internals

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Serving engines (**vLLM**, **SGLang**, **TensorRT-LLM**) maximise throughput under latency targets.
- **Continuous batching** schedules per decode step; **paged attention** stores KV in blocks for near-zero fragmentation.
- **Chunked prefill** splits long prompts to interleave with decode and keep latency stable; **prefix caching** reuses KV for shared prompt prefixes.
- **Prefill/decode disaggregation** runs the two phases on separate GPU pools, transferring the KV cache between them.
- Also: speculative decoding, quantised weights and KV, tensor/expert parallelism, and SLO-aware schedulers.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Why disaggregate prefill and decode?* — Prefill is compute-bound and bursty, decode is memory-bound and latency-sensitive; separate pools stop long prefills stalling decodes and let each be tuned (at the cost of moving KV).
2. *How does prefix caching help?* — Requests sharing a system prompt or chat history reuse its stored KV blocks instead of recomputing prefill.
3. *What does chunked prefill fix?* — A long prompt's prefill blocking ongoing decodes; splitting it lets each step mix some prefill with decode tokens.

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
- Q:: Name three LLM serving engines. ;; A:: vLLM, SGLang, TensorRT-LLM.
- Q:: What does a block table map? ;; A:: A sequence's logical KV blocks to physical blocks in GPU memory.
- Q:: What is radix attention in SGLang? ;; A:: Prefix sharing of KV cache organised as a radix tree.
- Q:: Key serving metrics? ;; A:: Throughput, TTFT, inter-token latency (TPOT), and percentiles of each.
- Q:: What limits concurrent requests? ;; A:: KV cache memory.

## You can now…
- [ ] TODO

## References
TODO
