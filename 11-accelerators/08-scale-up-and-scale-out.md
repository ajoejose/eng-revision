---
title: "Scale-up and scale-out"
tier: brief
crash: 4w
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Scale-up and scale-out

> **Prereqs:** [interconnects](../02-computer-architecture/12-interconnects.md), [distributed and collectives](../10-dl-fundamentals/12-distributed-and-collectives.md) · **Home of:** scale-up vs scale-out · **Used by:** [networking for AI](../10-dl-fundamentals/13-networking-for-ai.md), [trends](../17-industry-landscape/03-trends.md)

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
Frontier models don't fit on one chip, and training them takes thousands. How chips are connected decides which parallelism strategies work and how much time goes to communication instead of math.

## Mental model
Two tiers with a big bandwidth gap:
```
scale-up domain (one "big GPU"):   NVLink/NVSwitch, TPU ICI, Infinity Fabric      ~0.4–1.8 TB/s per device
scale-out network (many domains):   InfiniBand, RoCE Ethernet                       ~50–100 GB/s per device (400–800 Gb/s NIC)
```
Put the chattiest parallelism inside the fast tier.

## Core concepts
- **Scale-up**: H100 NVLink 4 at 900 GB/s per GPU (8-GPU HGX node via NVSwitch); Blackwell NVLink 5 at 1.8 TB/s and NVL72 racks (72 GPUs in one NVLink domain); MI300X nodes with 8 GPUs fully connected by Infinity Fabric; TPU pods connected by ICI in 2D/3D tori (v5p: 1,200 GB/s bidirectional per chip; v6e: 800 GB/s).
- **Scale-out**: one 400–800 Gb/s NIC per GPU (50–100 GB/s), fat-tree or rail-optimised topologies, RDMA.
- **Mapping parallelism to tiers**:
| Parallelism | Traffic | Tier |
|---|---|---|
| Tensor parallel | all-reduce/all-gather every layer | scale-up |
| Expert parallel (MoE) | all-to-all every MoE layer | scale-up preferred |
| Pipeline parallel | point-to-point activations | either |
| Data parallel / FSDP | gradient reduce-scatter/all-gather per step | scale-out |
- **Overlap**: start gradient all-reduce for finished layers while backward continues; prefetch FSDP shards; overlap TP collectives with matmuls (async TP).
- **Back-of-envelope**: all-reduce time ≈ 2·(n−1)/n · bytes / link bandwidth (ring). 1 GB of gradients over 50 GB/s ≈ 40 ms; over 900 GB/s ≈ 2 ms.

## In my work
Client NPUs don't scale out, but the same tiering appears inside the chip: AIE cores talk to neighbours through shared memory and cascade streams (fast, local), and to distant tiles through memory tiles and the stream switch (slower). Mapping work so heavy communication stays between neighbours is the on-chip version of "keep tensor parallel inside NVLink".

## Across the industry
| System | Scale-up domain | Scale-out |
|---|---|---|
| NVIDIA HGX H100 | 8 GPUs, NVSwitch | InfiniBand/Ethernet |
| NVIDIA GB200 NVL72 | 72 GPUs, NVLink 5 | InfiniBand/Ethernet |
| AMD MI300X platform | 8 GPUs, Infinity Fabric | RoCE/InfiniBand |
| Google TPU v5p | pod via ICI 3D torus (+ OCS) | data-center network |

## Gotchas
- Quoted NVLink numbers are bidirectional totals; per direction is half.
- Topology matters: a ring across sockets or switches can be bottlenecked by its slowest hop.
- Communication that can't overlap (blocking all-to-all in MoE) shows up directly in step time.

## Recall
- Q:: Example scale-up fabrics? ;; A:: NVLink/NVSwitch, TPU ICI, AMD Infinity Fabric.
- Q:: Example scale-out fabrics? ;; A:: InfiniBand, RoCE Ethernet.
- Q:: Roughly how much faster is scale-up? ;; A:: About 10× per device.
- Q:: What is an NVLink domain? ;; A:: A group of GPUs connected all-to-all by NVLink switches.
- Q:: Why does placement matter? ;; A:: Heavy-communication groups must sit inside the fast domain.

## You can now…
- [ ] Place each parallelism type on the right tier
- [ ] Estimate ring all-reduce time from bytes and bandwidth
- [ ] Explain compute–communication overlap strategies

## References
- NVIDIA NVLink and GB200 NVL72 documentation
- Google Cloud TPU v5p and v6e documentation
- Shoeybi et al., Megatron-LM (2019); Rajbhandari et al., ZeRO (2020)
