---
title: "Design rounds with rubrics"
tier: core
crash: 72h
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Design rounds with rubrics

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** 8–10 prompts: NPU compiler, fusion pass, map a transformer, serve a 70B model, runtime allocator, read a slow trace; what a strong answer covers

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Use one structure for every design prompt: **requirements and constraints → napkin numbers → high-level design → deep dive on the hardest part → trade-offs → validation and testing → how it evolves.**
- Start with numbers: model size, batch, latency target, memory, bandwidth, FLOPs. They decide the design.
- Drive the conversation: propose a design, explain why, and name what you'd measure to confirm it.
- Senior answers cover failure modes, debuggability, testing, rollout and who maintains it, not just the happy path.
- Practise these prompts: NPU compiler for a new chip · a fusion pass · map a transformer layer onto an accelerator · serve a 70B model on N GPUs · a device memory allocator for a runtime · explain a slow profiler trace.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Design a compiler for a new NPU. Where do you start?* — Ask about the hardware (compute units, memory hierarchy, data movement, ISA) and workloads. Then: frontend (ONNX/torch → MLIR), graph optimisations, tiling and mapping to the memory hierarchy, scheduling data movement, kernel codegen or a library of hand-written kernels, runtime interface, and a testing and performance-tracking story.
2. *How would you serve a 70B model on 8 GPUs?* — Numbers first: 140 GB BF16 weights → tensor parallel across 8 (≈17.5 GB each) leaves room for KV cache. Continuous batching, paged KV, quantised weights or KV if needed, prefill/decode scheduling, and metrics (TTFT, TPOT, throughput).
3. *What separates a senior design answer?* — Quantified trade-offs, explicit alternatives with reasons to reject them, failure modes and testing, and a plan to measure and iterate.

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
- Q:: Seven steps of a design answer? ;; A:: Requirements, numbers, high-level design, deep dive, trade-offs, validation/testing, evolution.
- Q:: Why do numbers come early in a design round? ;; A:: They show which resource is the bottleneck, which decides the architecture.
- Q:: What goes in a fusion pass design? ;; A:: Legality (dependences, broadcast/reduction shapes), a profitability model (memory saved vs recomputation and register pressure), the IR level it runs on, and tests.
- Q:: What does a runtime memory allocator for an accelerator need? ;; A:: Alignment, pinned or device-visible memory, pooling to avoid expensive allocations, fragmentation handling, lifetime tracking (liveness-based reuse), and debugging hooks.
- Q:: How do you end a design round? ;; A:: Summarise the design, the main risks and what you'd build or measure first.

## You can now…
- [ ] TODO

## References
TODO
