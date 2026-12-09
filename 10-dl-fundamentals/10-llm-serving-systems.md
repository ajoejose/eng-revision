---
title: "LLM serving systems"
tier: core
crash: 1w
roles: [runtime, kernel]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# LLM serving systems

> **Prereqs:** [LLM inference](09-llm-inference.md), [FlashAttention](../15-kernels-hpc/09-attention-and-flashattention.md), [virtual memory](../03-os/07-virtual-memory.md) · **Home of:** LLM serving system design · **Used by:** [design rounds](../18-interview/05-design-rounds.md)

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

Serving LLMs to many users is a systems problem on top of the kernel problem: requests arrive with different lengths at different times, KV caches compete for memory, and latency targets must be met while keeping expensive GPUs busy. Engines like vLLM, SGLang and TensorRT-LLM solve it with scheduling and memory-management ideas borrowed from operating systems. Frontier-lab and infra interviews ask you to design or reason about these systems.

## Mental model

A restaurant with one very fast chef (the GPU) who cooks every table's next course in a single batch per round. Tables arrive and leave at any time; the head waiter (scheduler) decides who gets served each round, and the kitchen's shelf space (KV memory) is allocated in fixed-size bins so no space is wasted.

```
 requests ─► scheduler (per step) ─► batch = {decode tokens of running seqs + prefill chunks}
                │                         │
                └── KV block manager ◄────┘  (paged blocks, prefix cache, eviction/swap)
                          │
                    model executor: fused kernels, paged attention, TP/PP/EP
```

**Where the analogy breaks:** the chef's speed per round depends on how many bytes must be read (weights + KV), so mixing compute-heavy prefill and memory-heavy decode in one round is a balancing act.

## Core concepts

### 1. Continuous batching
Schedule at the granularity of one decode step: finished sequences leave and new ones join every step, instead of waiting for a whole static batch to finish. Raises throughput several times over static batching.

### 2. Paged attention and KV memory management
Store each sequence's KV cache in fixed-size blocks mapped through a block table (like virtual memory pages), so memory isn't reserved for the maximum length and fragmentation is near zero. Blocks can be shared (copy-on-write) between sequences with common prefixes.

### 3. Prefix caching
Reuse KV blocks for repeated prompt prefixes (system prompts, chat history, few-shot examples). SGLang's RadixAttention organises cached prefixes in a radix tree.

### 4. Chunked prefill
Split long prompts into chunks processed alongside decode steps, so one huge prefill doesn't stall everyone's token stream; balances TTFT and TPOT.

### 5. Prefill/decode disaggregation
Run prefill and decode on separate GPU pools, transferring the KV cache between them; each pool is sized and tuned for its phase (compute vs bandwidth), at the cost of KV transfer bandwidth.

### 6. Other components
Speculative decoding, quantised weights and KV, tensor/pipeline/expert parallelism, structured output (grammar-constrained decoding), multi-LoRA serving, and SLO-aware admission control.

### Running example
Serving the 8B model on one H100 (80 GB): weights 16 GB leave ≈ 60 GB for KV blocks ≈ 480k tokens at 128 KB/token. With paged blocks of 16 tokens, the scheduler can run, for example, 100 concurrent sequences averaging 4k tokens, admitting new ones as others finish; without paging, reserving 8k tokens per sequence would cap it near 60.

### 🔬 P2: Scheduling and systems details
Preemption by swapping or recomputing KV, fairness and priority policies, KV transfer over RDMA in disaggregated setups, multi-node serving for MoE (expert parallel all-to-all), and cost models for goodput under latency SLOs.

## In my work

Prompts:
- Which of these ideas apply to on-device serving on an NPU (single user, multiple apps, limited memory)?
- How would paged KV management interact with an NPU's DMA and buffer allocation model?

## Across the industry

| | vLLM | SGLang | TensorRT-LLM | TGI | llama.cpp |
|---|---|---|---|---|---|
| Batching | continuous | continuous | in-flight batching | continuous | basic batching / single user |
| KV management | PagedAttention | RadixAttention (prefix tree) | paged KV | paged | contiguous cache, quantised KV |
| Strength | broad model support | prefix reuse, structured output | NVIDIA-optimised kernels | HF integration | CPU/edge, quantisation |

## Gotchas

- **Measuring throughput without latency percentiles** (p50/p99 TTFT and TPOT).
- **Ignoring KV transfer cost** in disaggregation designs.
- **Prefix caching with per-request system prompts** that differ slightly (no reuse).

## Recall
- Q:: Name three LLM serving engines. ;; A:: vLLM, SGLang, TensorRT-LLM.
- Q:: What does a block table map? ;; A:: A sequence's logical KV blocks to physical blocks in GPU memory.
- Q:: What is radix attention in SGLang? ;; A:: Prefix sharing of KV cache organised as a radix tree.
- Q:: Key serving metrics? ;; A:: Throughput, TTFT, inter-token latency (TPOT), and percentiles of each.
- Q:: What limits concurrent requests? ;; A:: KV cache memory.

## You can now…
- [ ] Explain continuous batching and why it beats static batching.
- [ ] Explain paged KV memory and prefix caching.
- [ ] Explain chunked prefill and prefill/decode disaggregation trade-offs.
- [ ] Size KV capacity and concurrency for a model on one GPU.

## References
- W. Kwon et al., *Efficient Memory Management for LLM Serving with PagedAttention*, SOSP 2023.
- L. Zheng et al., *SGLang: Efficient Execution of Structured Language Model Programs*, 2024.
- Y. Zhong et al., *DistServe: Disaggregating Prefill and Decoding*, OSDI 2024.
