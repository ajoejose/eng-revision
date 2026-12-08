---
title: "Scale-up and scale-out"
tier: brief
crash: 4w
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Scale-up and scale-out

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** NVLink domains vs networks, compute/communication overlap (links 10/12)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- **Scale-up**: tightly connect accelerators into one fast domain (NVLink/NVSwitch, TPU ICI, Infinity Fabric) for tensor and expert parallelism.
- **Scale-out**: connect many domains over a network (InfiniBand, RoCE Ethernet) for data and pipeline parallelism.
- Scale-up bandwidth is roughly an order of magnitude higher than scale-out per accelerator.
- Overlap communication with computation so the network hides behind math.
- Collective algorithms and parallelism choices: [10/12](../10-dl-fundamentals/12-distributed-and-collectives.md).

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Which parallelism goes on scale-up links?* — Tensor (and often expert) parallelism, because it communicates every layer.
2. *Which works over scale-out networks?* — Data and pipeline parallelism, which communicate less often or less per byte of compute.
3. *How do you hide communication cost?* — Overlap it with computation: start gradient all-reduce buckets during backward, prefetch shards in FSDP.

</details>
<!-- p0:end -->

---

<!-- brief page: keep the 2-minute box plus short, complete basics. Drop sections that don't apply. -->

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
- Q:: Example scale-up fabrics? ;; A:: NVLink/NVSwitch, TPU ICI, AMD Infinity Fabric.
- Q:: Example scale-out fabrics? ;; A:: InfiniBand, RoCE Ethernet.
- Q:: Roughly how much faster is scale-up? ;; A:: About 10× per device.
- Q:: What is an NVLink domain? ;; A:: A group of GPUs connected all-to-all by NVLink switches.
- Q:: Why does placement matter? ;; A:: Heavy-communication groups must sit inside the fast domain.

## You can now…
- [ ] TODO

## References
TODO
