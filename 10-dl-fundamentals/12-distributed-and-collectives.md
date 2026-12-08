---
title: "Distributed execution and collectives"
tier: core
crash: 1w
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Distributed execution and collectives

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** data/tensor/pipeline/expert/context parallelism, ZeRO/FSDP, all-reduce and friends, ring vs tree, overlap

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- **Data parallelism**: replicate the model, split the batch, all-reduce gradients; **ZeRO/FSDP** shard optimiser state, gradients and weights to save memory.
- **Tensor parallelism**: split each layer's matrices across devices (all-reduce or all-gather per layer); needs fast links.
- **Pipeline parallelism**: split layers into stages with micro-batches; **expert** and **context/sequence** parallelism split experts and long sequences.
- Collectives: all-reduce, all-gather, reduce-scatter, broadcast, all-to-all; **ring** all-reduce is bandwidth-optimal, **tree** is lower latency.
- Overlap communication with computation (bucketed gradient all-reduce during backward).

**Must-know numbers and formulas**
- Ring all-reduce time ≈ 2(n−1)/n × size ÷ bandwidth.
- All-reduce = reduce-scatter + all-gather.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Data vs tensor vs pipeline parallelism?* — Data: split the batch, replicate weights. Tensor: split each layer's matrices across devices. Pipeline: split the layer stack into stages.
2. *What does FSDP/ZeRO save?* — It shards optimiser state, gradients and parameters across data-parallel ranks, gathering parameters only when a layer runs.
3. *Why is ring all-reduce bandwidth-optimal?* — Each device sends and receives about 2(n−1)/n of the data regardless of n, using all links evenly.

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
- Q:: All-reduce as two collectives? ;; A:: Reduce-scatter then all-gather.
- Q:: Which parallelism needs the fastest interconnect? ;; A:: Tensor parallelism.
- Q:: What is a pipeline bubble? ;; A:: Idle time at pipeline start and end; reduced with more micro-batches.
- Q:: Library for NVIDIA collectives? ;; A:: NCCL (RCCL on AMD).
- Q:: What does context parallelism split? ;; A:: The sequence dimension across devices.

## You can now…
- [ ] TODO

## References
TODO
