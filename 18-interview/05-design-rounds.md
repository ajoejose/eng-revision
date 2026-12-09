---
title: "Design rounds with rubrics"
tier: core
crash: 72h
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Design rounds with rubrics

> **Prereqs:** most of Part C · **Home of:** domain design rounds with rubrics · **Used by:** crash paths, weekly mocks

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

Senior and staff roles are levelled largely on design rounds: open-ended problems where the interviewer watches how you frame requirements, use numbers, choose architectures and handle trade-offs. For ML compiler, kernel and infra roles, the prompts are domain-specific. A repeatable structure and practised prompts with rubrics make these rounds predictable.

## Mental model

Consulting for a client. Understand what they actually need, size the problem with numbers, propose a design, go deep where it's hardest, be honest about trade-offs, and leave them with a plan to build and validate it.

```
 1. requirements & constraints (workloads, hardware, latency/throughput, scale)
 2. numbers (napkin math: FLOPs, bytes, memory, bandwidth)
 3. high-level design (components and data flow)
 4. deep dive (the hardest part)
 5. trade-offs & alternatives
 6. validation & testing, observability
 7. evolution (next hardware, new models, scaling)
```

**Where the analogy breaks:** the interviewer will push in a direction they care about; follow them while keeping the structure.

## Core concepts

### The prompts and what a strong answer covers

1. **Design a compiler for a new NPU.** Frontends (ONNX/torch → MLIR), graph optimisations, tiling and mapping to the memory hierarchy, data-movement scheduling, kernel strategy (library vs codegen), runtime interface, testing tiers, performance tracking. Strong answers ask about the hardware first.
2. **Design a fusion pass.** Legality (dependences, shapes, reductions), profitability (bytes saved vs recomputation and register/scratchpad pressure), IR level, interaction with tiling, tests.
3. **Map a transformer layer onto an accelerator.** Per-op mapping (matmuls on matrix units, softmax/norm on vector units), tiling to memory, fused attention, quantisation, data movement and overlap, bottleneck analysis with numbers.
4. **Serve a 70B model on N GPUs.** Memory (140 GB BF16), parallelism (TP within a node), KV cache sizing, continuous batching, paged KV, quantisation options, latency metrics, failure handling.
5. **Design a device memory allocator for a runtime.** Alignment, pinned/device-visible memory, pooling, fragmentation, lifetime-based reuse, multi-stream safety, debugging hooks.
6. **Explain a slow trace.** Read the timeline: gaps (launch overhead, host sync), serialised copies, low-occupancy kernels; propose fixes and how to measure them.
7. **Design an autotuning system.** Search space, cost model vs measurement, caching, fallbacks, CI integration.
8. **Design an on-device LLM runtime for a laptop NPU.** Bandwidth-bound decode, int4 weights, NPU/GPU/CPU split, memory limits, power.

### Rubric (what interviewers look for)
- **Framing:** asks clarifying questions, states assumptions.
- **Quantitative:** uses numbers to justify decisions.
- **Architecture:** clear components and data flow.
- **Depth:** real detail in at least one hard area.
- **Trade-offs:** alternatives with reasons to reject them.
- **Operational:** testing, monitoring, failure modes, rollout.
- **Communication:** drives the discussion, summarises.

### Running example: opening of prompt 4
"140 GB of BF16 weights need at least two 80 GB GPUs; with KV cache headroom I'd use tensor parallelism across 4 or 8 GPUs in one NVLink domain. Llama-3-70B's KV cache is ≈320 KB per token, so 32 users × 8k context ≈ 86 GB: KV memory, not weights, sets concurrency…" ([napkin math](../00-crash/napkin-math.md)).

### 🔬 P2: Staff-level signals
Org and roadmap thinking (what to build first, how teams split the work), build vs buy, migration plans, and how the design handles the next two hardware generations.

## In my work

Prompts:
- Prepare prompt 1 using public knowledge of the XDNA/mlir-aie stack as your reference design, without internal details.
- Record yourself answering prompt 3 in 30 minutes and score it with the rubric.

## Across the industry

| Company | Typical design focus |
|---|---|
| NVIDIA / AMD / chip startups | compiler or kernel architecture for their hardware |
| Google | XLA/TPU compilation, sharding |
| Meta | PyTorch compiler, inference serving |
| Frontier labs | distributed training/serving systems, performance |

## Gotchas

- **Jumping to a solution** without requirements or numbers.
- **Staying shallow everywhere** instead of deep somewhere.
- **Ignoring testing and failure modes.**

## Recall
- Q:: Seven steps of a design answer? ;; A:: Requirements, numbers, high-level design, deep dive, trade-offs, validation/testing, evolution.
- Q:: Why do numbers come early in a design round? ;; A:: They show which resource is the bottleneck, which decides the architecture.
- Q:: What goes in a fusion pass design? ;; A:: Legality (dependences, broadcast/reduction shapes), a profitability model (memory saved vs recomputation and register pressure), the IR level it runs on, and tests.
- Q:: What does a runtime memory allocator for an accelerator need? ;; A:: Alignment, pinned or device-visible memory, pooling to avoid expensive allocations, fragmentation handling, lifetime tracking (liveness-based reuse), and debugging hooks.
- Q:: How do you end a design round? ;; A:: Summarise the design, the main risks and what you'd build or measure first.

## You can now…
- [ ] Run a design round with the seven-step structure.
- [ ] Answer the eight practice prompts with numbers and trade-offs.
- [ ] Score yourself with the rubric.
- [ ] Show depth in at least one hard area per prompt.

## References
- M. Kleppmann, *Designing Data-Intensive Applications* (for general system-design habits).
- Chip Huyen, *Designing Machine Learning Systems*.
- Papers referenced in sections 10–15 (serving, compilers, attention) for domain depth.
