---
title: "Distributed execution and collectives"
tier: core
crash: 1w
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Distributed execution and collectives

> **Prereqs:** [how networks learn](01-how-networks-learn.md), [interconnects](../02-computer-architecture/12-interconnects.md) · **Home of:** parallelism strategies and collectives · **Used by:** [scale-up and scale-out](../11-accelerators/08-scale-up-and-scale-out.md), [networking for AI](13-networking-for-ai.md)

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

Large models don't fit on one device, and training them on one would take years. Distributed execution splits data, layers, tensors or experts across many accelerators, connected by collectives (all-reduce and friends). Choosing the split and overlapping communication with compute decides whether a 1000-GPU job runs at 50% or 15% efficiency. Infra and frontier-lab interviews test this heavily.

## Mental model

A large construction project with many crews. You can give each crew a copy of the blueprint and a different building (data parallelism), split each wall between crews (tensor parallelism), give crews different floors in sequence (pipeline parallelism), or send specialist work to specialist crews (expert parallelism). Every arrangement needs meetings (collectives); the art is keeping meetings short and overlapping them with work.

```
 collectives on 4 devices:
   all-reduce:      [a][b][c][d] → each gets a+b+c+d
   reduce-scatter:  [a][b][c][d] → device i gets part i of the sum
   all-gather:      [p0][p1][p2][p3] → each gets p0|p1|p2|p3
   all-to-all:      each device sends a different piece to every other (MoE routing)
   all-reduce = reduce-scatter + all-gather
```

**Where the analogy breaks:** communication bandwidth varies by orders of magnitude between links (NVLink inside a node vs network between nodes), so where a crew sits matters.

## Core concepts

### 1. Data parallelism (DP)
Replicate the model, split the batch, all-reduce gradients after backward. **ZeRO / FSDP** shard optimiser state, gradients and weights across DP ranks, gathering weights just before each layer runs; memory per device drops roughly by the DP degree.

### 2. Tensor parallelism (TP)
Split matrices inside each layer: column-split the first FFN matmul, row-split the second, so one all-reduce per block is needed (Megatron-style). Communicates every layer → needs fast scale-up links (NVLink).

### 3. Pipeline parallelism (PP)
Split layers into stages on different devices; feed micro-batches so stages work concurrently. Pipeline bubbles (idle time at start/end) shrink with more micro-batches and schedules like 1F1B or interleaved stages.

### 4. Expert and context parallelism
**EP:** place MoE experts on different devices; tokens travel via all-to-all. **Context/sequence parallelism:** split long sequences across devices (ring attention passes K/V blocks around).

### 5. Collective algorithms and cost
Ring all-reduce time ≈ 2(n−1)/n × size ÷ link bandwidth (bandwidth-optimal); tree algorithms have lower latency for small messages. NCCL/RCCL choose algorithms based on topology. **Overlap:** bucket gradients and start all-reduce during backward; prefetch FSDP shards.

### Running example
Training an 8B model with Adam (≈16 B/param ≈ 128 GB of state) on 8 GPUs with FSDP: ≈16 GB of state per GPU plus activations. Each step all-gathers weights (≈16 GB in BF16 total) and reduce-scatters gradients (≈16 GB); at 450 GB/s per direction that's tens of milliseconds, which must overlap with compute.

### 🔬 P2: Parallelism planning
3D/4D parallelism combinations, automatic sharding (GSPMD, Alpa), compute–communication overlap via async collectives and kernel fusion, fault tolerance and checkpointing at scale, and topology-aware placement.

## In my work

Prompts:
- Which of these concepts apply inside one AIE array (partitioning work across tiles, collectives via cascade and memory tiles)?
- How would you explain the relationship between on-chip spatial partitioning and multi-device tensor parallelism?

## Across the industry

| Framework | DP / FSDP | TP | PP | EP |
|---|---|---|---|---|
| PyTorch (FSDP2, DTensor) | yes | yes | yes | via libraries |
| Megatron-LM | yes | yes | yes | yes |
| DeepSpeed | ZeRO 1–3 | yes | yes | yes |
| JAX (GSPMD / shard_map) | sharding annotations | yes | via shard_map | yes |

## Gotchas

- **TP across slow links** makes communication dominate.
- **Ignoring pipeline bubbles** when choosing micro-batch counts.
- **Unbalanced MoE routing** causing stragglers.
- **Not overlapping communication**, leaving GPUs idle during collectives.

## Recall
- Q:: All-reduce as two collectives? ;; A:: Reduce-scatter then all-gather.
- Q:: Which parallelism needs the fastest interconnect? ;; A:: Tensor parallelism.
- Q:: What is a pipeline bubble? ;; A:: Idle time at pipeline start and end; reduced with more micro-batches.
- Q:: Library for NVIDIA collectives? ;; A:: NCCL (RCCL on AMD).
- Q:: What does context parallelism split? ;; A:: The sequence dimension across devices.

## You can now…
- [ ] Explain DP, FSDP/ZeRO, TP, PP, EP and context parallelism.
- [ ] Describe the main collectives and the ring all-reduce cost.
- [ ] Choose a parallelism layout for a model given memory and interconnect.
- [ ] Explain how communication is overlapped with compute.

## References
- M. Shoeybi et al., *Megatron-LM*, 2019; D. Narayanan et al., *Efficient Large-Scale Language Model Training on GPU Clusters*, SC 2021.
- S. Rajbhandari et al., *ZeRO: Memory Optimizations Toward Training Trillion Parameter Models*, SC 2020.
- NVIDIA NCCL documentation (collective algorithms).
