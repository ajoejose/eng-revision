---
title: "Networking for AI clusters"
tier: brief
crash: 4w
roles: [runtime]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Networking for AI clusters

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** TCP vs RDMA, InfiniBand vs RoCE, NCCL topology awareness, scale-up vs scale-out fabrics

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Distributed training and serving depend on the network: collectives move gigabytes per step.
- **RDMA** reads and writes remote memory without the remote CPU, with very low latency; TCP goes through kernels on both sides.
- **InfiniBand** is a native RDMA fabric; **RoCE** runs RDMA over Ethernet (needs lossless or congestion-controlled networks).
- **GPUDirect RDMA** lets NICs read and write GPU memory directly.
- **NCCL** detects topology (NVLink, PCIe, NIC placement) and picks ring or tree algorithms; scale-up (NVLink domain) vs scale-out (network) bandwidths differ by ~10×.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Why RDMA for AI clusters?* — It moves data directly between memories with microsecond latency and near-line-rate bandwidth without CPU copies, which collectives need.
2. *InfiniBand vs RoCE?* — InfiniBand is a dedicated RDMA fabric with built-in flow control; RoCE carries RDMA over Ethernet, cheaper and familiar but needs careful congestion control.
3. *What is GPUDirect RDMA?* — NICs access GPU memory directly over PCIe, avoiding staging through host memory.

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
- Q:: What does NCCL choose automatically? ;; A:: Algorithms and paths based on the detected topology.
- Q:: Scale-up vs scale-out? ;; A:: Within an NVLink domain vs across the network.
- Q:: What does RoCE stand for? ;; A:: RDMA over Converged Ethernet.
- Q:: Why place NICs near GPUs on the PCIe tree? ;; A:: To avoid crossing CPU sockets or extra switches.
- Q:: Main network cost in data-parallel training? ;; A:: Gradient all-reduce.

## You can now…
- [ ] TODO

## References
TODO
