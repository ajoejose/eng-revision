---
title: "Memory hierarchy"
tier: core
crash: 72h
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Memory hierarchy

> **Prereqs:** [caches](05-caches.md) · **Home of:** DRAM, HBM, bandwidth vs latency, prefetching, NUMA · **Used by:** [roofline](10-performance-models.md), [LLM inference](../10-dl-fundamentals/09-llm-inference.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- **Latency and bandwidth are different problems.** Latency is the time for one access; bandwidth is bytes per second when many accesses are in flight.
- SRAM (caches, scratchpads) is fast and small; DRAM is dense and slow, organised in channels, banks and rows; **HBM** stacks DRAM next to the processor with a very wide bus.
- Hardware hides latency with **prefetchers** (detect strides) and **memory-level parallelism**: many outstanding misses at once (MSHRs, many threads, DMA queues).
- Little's law: bytes in flight = bandwidth × latency. Not enough requests in flight → you can't reach peak bandwidth.
- On multi-socket machines, **NUMA** makes remote memory slower: place data near the cores that use it.

**Must-know numbers and formulas**
- DRAM latency ≈ 80–100 ns.
- DDR5-4800, one 64-bit channel ≈ 38 GB/s; a desktop with 2 channels ≈ 77 GB/s.
- One HBM3 stack ≈ 1024-bit bus × 6.4 Gb/s ≈ 819 GB/s; H100 SXM = 3.35 TB/s total (NVIDIA datasheet).
- Bytes in flight needed = bandwidth × latency (50 GB/s × 100 ns = 5 KB ≈ 78 lines).

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Why do accelerators use HBM instead of DDR?* — ML kernels are often memory-bound; HBM gives several TB/s through a very wide, short interface on the package, at the cost of capacity and price.
2. *A loop reads memory sequentially but gets far below peak bandwidth. Why?* — Not enough requests in flight: a single thread with dependent loads is latency-bound. Fix with more threads, unrolled independent loads, software prefetch or DMA.
3. *What is a DRAM row-buffer hit?* — DRAM reads a whole row into a row buffer; further accesses to the same open row are faster than opening a new row, so sequential access patterns are cheaper.

</details>
<!-- p0:end -->

---

## Why it exists

Compute has grown much faster than memory speed, so most ML workloads are limited by how quickly data arrives. Understanding DRAM and HBM, the difference between latency and bandwidth, and how hardware hides latency explains why decode is slow, why accelerators use HBM, and why kernels must keep many requests in flight.

## Mental model

A water supply: latency is how long water takes to arrive after opening the tap; bandwidth is how much flows per second once it's running. A long pipe (high latency) can still deliver lots of water if it's wide and you keep it full (many requests in flight).

```
 level          capacity        latency        bandwidth (order of magnitude)
 registers      KBs             < 1 ns         —
 L1/L2/L3       KBs–tens of MB  1–20 ns        TB/s aggregate
 DRAM (DDR5)    GBs–TBs         ~80–100 ns     ~40–50 GB/s per channel
 HBM3           tens of GB      ~100+ ns       ~0.8 TB/s per stack, 3–5+ TB/s per GPU
 PCIe 5 x16     —               ~1 µs          ~64 GB/s each way
```

**Where the analogy breaks:** DRAM has internal structure (banks, rows) that makes access patterns matter, not just volume.

## Core concepts

### 1. DRAM organisation
Channels → ranks → banks → rows → columns. Reading opens a row into a row buffer; further accesses to the open row are cheaper (row-buffer hits). Sequential access patterns use bandwidth efficiently; random access pays activation costs.

### 2. HBM
Stacks of DRAM dies on the same package as the processor, connected by a very wide interface (1024 bits per stack). Much higher bandwidth and better energy per bit than DDR, but limited capacity and higher cost. The main memory of datacenter accelerators.

### 3. Latency vs bandwidth and Little's law
Bytes in flight = bandwidth × latency. To use 3.35 TB/s with ~500 ns effective latency, a GPU needs ~1.7 MB of requests outstanding, hence thousands of threads or deep async copy pipelines. CPUs rely on out-of-order windows, prefetchers and many cores.

### 4. Prefetching and memory-level parallelism
Hardware prefetchers detect streams and strides and fetch ahead. Software prefetch, async copies (cp.async, TMA) and DMA queues do the same explicitly. Miss-handling resources (MSHRs) cap how many misses a core can have outstanding.

### 5. NUMA
In multi-socket systems each socket has local memory; remote memory is slower and has less bandwidth. Allocate and touch data on the node that uses it (first-touch policy, `numactl`).

### Running example
Decode for an 8B BF16 model reads 16 GB of weights per token. On a GPU with 3.35 TB/s: ≈ 4.8 ms per token. On a Ryzen AI 300 laptop with ≈ 120 GB/s (LPDDR5X-7500 on a 128-bit bus): ≈ 130 ms per token. Same model, same FLOPs; memory bandwidth decides the speed.

### 🔬 P2: Memory-system details
Bank conflicts and address interleaving, refresh, memory controller scheduling, CXL-attached memory tiers, and energy per bit across DDR, LPDDR, HBM and on-chip SRAM.

## In my work

Prompts:
- XDNA shares LPDDR with CPU and GPU. How does contention from other engines affect NPU throughput?
- How do memory tiles on AIE-ML play the role of a small, fast level in this hierarchy?

## Across the industry

| Device class | Main memory | Typical bandwidth |
|---|---|---|
| Datacenter GPU / TPU | HBM | ~1–8 TB/s |
| Desktop CPU | DDR5 | ~60–100 GB/s |
| Laptop SoC (CPU + GPU + NPU) | LPDDR5X | ~120–128 GB/s (Ryzen AI 300, 128-bit) to 256 GB/s (Ryzen AI Max, 256-bit) |
| Phone SoC | LPDDR | ~50–100 GB/s |

## Gotchas

- **Confusing latency-bound with bandwidth-bound:** a single pointer chase uses almost no bandwidth.
- **Peak bandwidth assumptions:** achievable is usually 70–90% of peak.
- **Ignoring NUMA** on multi-socket servers.

## Recall
- Q:: Define latency and bandwidth for memory. ;; A:: Latency: time for one access to complete. Bandwidth: data transferred per second when the system is busy.
- Q:: What is memory-level parallelism? ;; A:: Having many cache misses outstanding at the same time so their latencies overlap.
- Q:: State Little's law for memory. ;; A:: Bytes in flight = bandwidth × latency.
- Q:: What does a hardware prefetcher do? ;; A:: Detects regular access patterns (e.g. constant strides) and fetches lines before they're requested.
- Q:: What is NUMA and its main rule? ;; A:: Non-uniform memory access: memory attached to another socket is slower to reach. Allocate data on the node whose cores use it (first-touch, numactl).
- Q:: Why is HBM bandwidth high but capacity low? ;; A:: Stacked dies with a very wide (1024-bit per stack) interface next to the processor; stacking and packaging limit the number of stacks and their size.

## You can now…
- [ ] Explain DRAM organisation and row-buffer effects.
- [ ] Explain why accelerators use HBM and its trade-offs.
- [ ] Apply Little's law to compute required requests in flight.
- [ ] Estimate decode speed from memory bandwidth.

## References
- B. Jacob, S. Ng, D. Wang, *Memory Systems: Cache, DRAM, Disk*.
- U. Drepper, *What Every Programmer Should Know About Memory*.
- JEDEC HBM3 and DDR5 overviews; vendor GPU whitepapers.
