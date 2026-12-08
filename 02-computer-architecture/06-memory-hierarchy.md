---
title: "Memory hierarchy"
tier: core
crash: 72h
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Memory hierarchy

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** SRAM vs DRAM vs HBM, bandwidth vs latency, prefetching, memory-level parallelism, NUMA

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
- One HBM3 stack ≈ 1024-bit bus × 6.4 Gb/s ≈ 819 GB/s; H100 ≈ 3.35 TB/s total *(verify)*.
- Bytes in flight needed = bandwidth × latency (50 GB/s × 100 ns = 5 KB ≈ 78 lines).

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Why do accelerators use HBM instead of DDR?* — ML kernels are often memory-bound; HBM gives several TB/s through a very wide, short interface on the package, at the cost of capacity and price.
2. *A loop reads memory sequentially but gets far below peak bandwidth. Why?* — Not enough requests in flight: a single thread with dependent loads is latency-bound. Fix with more threads, unrolled independent loads, software prefetch or DMA.
3. *What is a DRAM row-buffer hit?* — DRAM reads a whole row into a row buffer; further accesses to the same open row are faster than opening a new row, so sequential access patterns are cheaper.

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
- Q:: Define latency and bandwidth for memory. ;; A:: Latency: time for one access to complete. Bandwidth: data transferred per second when the system is busy.
- Q:: What is memory-level parallelism? ;; A:: Having many cache misses outstanding at the same time so their latencies overlap.
- Q:: State Little's law for memory. ;; A:: Bytes in flight = bandwidth × latency.
- Q:: What does a hardware prefetcher do? ;; A:: Detects regular access patterns (e.g. constant strides) and fetches lines before they're requested.
- Q:: What is NUMA and its main rule? ;; A:: Non-uniform memory access: memory attached to another socket is slower to reach. Allocate data on the node whose cores use it (first-touch, numactl).
- Q:: Why is HBM bandwidth high but capacity low? ;; A:: Stacked dies with a very wide (1024-bit per stack) interface next to the processor; stacking and packaging limit the number of stacks and their size.

## You can now…
- [ ] TODO

## References
TODO
