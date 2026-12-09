---
title: "Networking for AI clusters"
tier: brief
crash: 4w
roles: [runtime]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Networking for AI clusters

> **Prereqs:** [distributed and collectives](12-distributed-and-collectives.md), [scale-up and scale-out](../11-accelerators/08-scale-up-and-scale-out.md) · **Home of:** networking for AI clusters · **Used by:** [LLM serving systems](10-llm-serving-systems.md)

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
At cluster scale, step time = compute + the communication you couldn't hide. Gradients, activations and KV caches cross the network every step, so network design and the collective library decide how much of the expensive accelerator time is used.

## Mental model
```
GPU ─NVLink─ GPU          (scale-up, ~TB/s)
 │PCIe
NIC ─ leaf switch ─ spine ─ leaf ─ NIC ─ GPU      (scale-out, RDMA, 400–800 Gb/s per NIC)
```
Latency matters for small messages (decode, MoE), bandwidth for large ones (gradients).

## Core concepts
- **TCP/IP**: kernel networking on both ends, copies, interrupts; fine for control traffic, too slow and CPU-heavy for collectives.
- **RDMA**: the NIC reads/writes registered remote memory directly (one-sided ops), bypassing the remote CPU and kernel; microsecond latency, near line rate.
- **InfiniBand**: native RDMA fabric with credit-based, lossless flow control; NDR = 400 Gb/s per port, XDR = 800 Gb/s.
- **RoCE v2**: RDMA over UDP/IP Ethernet; needs lossless (PFC) or good congestion control (DCQCN); cheaper and multi-vendor (Ultra Ethernet Consortium work).
- **GPUDirect RDMA**: NIC DMAs straight to GPU memory; **GPUDirect Storage** for disks.
- **Topology**: fat-tree (full bisection) or rail-optimised (GPU i of every node on the same leaf switch, so same-rank traffic is one hop).
- **NCCL/RCCL**: detect NVLink/PCIe/NIC layout, build rings and trees, choose algorithm by message size; `NCCL_DEBUG=INFO` shows the chosen topology.
- **Bandwidth math**: 400 Gb/s = 50 GB/s. Ring all-reduce moves 2(n−1)/n × data per GPU.

## In my work
NPU laptops don't use datacenter networks, but serving systems that combine client NPUs with cloud models (hybrid inference) and any move to datacenter accelerator work will involve this layer. The transferable skill is the same one used on-chip: counting bytes per step and checking whether transfers overlap compute.

## Across the industry
| Fabric | Typical use |
|---|---|
| InfiniBand (NVIDIA Quantum) | most large training clusters |
| RoCE / Ethernet (Spectrum-X, Broadcom, UEC) | hyperscalers, cost-sensitive clusters |
| TPU ICI + DCN | Google TPU pods and multislice |
| AWS EFA (SRD protocol) | AWS Trainium and GPU instances |

## Gotchas
- NICs on the wrong PCIe switch or CPU socket halve achieved bandwidth.
- Small-message latency, not bandwidth, limits MoE all-to-all and decode-time collectives.
- RoCE without proper congestion control collapses under incast.

## Recall
- Q:: What does NCCL choose automatically? ;; A:: Algorithms and paths based on the detected topology.
- Q:: Scale-up vs scale-out? ;; A:: Within an NVLink domain vs across the network.
- Q:: What does RoCE stand for? ;; A:: RDMA over Converged Ethernet.
- Q:: Why place NICs near GPUs on the PCIe tree? ;; A:: To avoid crossing CPU sockets or extra switches.
- Q:: Main network cost in data-parallel training? ;; A:: Gradient all-reduce.

## You can now…
- [ ] Explain RDMA vs TCP and InfiniBand vs RoCE
- [ ] Convert Gb/s link speeds to per-GPU GB/s and estimate collective time
- [ ] Read NCCL's topology output

## References
- NVIDIA NCCL documentation
- NVIDIA GPUDirect RDMA documentation
- Ultra Ethernet Consortium specification overview
- Guo et al., RDMA over Commodity Ethernet at Scale (SIGCOMM 2016)
