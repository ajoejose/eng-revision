---
title: "CUDA basics"
tier: core
crash: 72h
roles: [kernel]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# CUDA basics

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** grid/block/warp, memory spaces, coalescing, bank conflicts, occupancy, streams

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- A kernel launch creates a **grid of blocks**; each **block** of threads runs on one SM and can share memory and synchronise (`__syncthreads()`); threads are scheduled in **warps** of 32.
- Memory spaces: **registers** (per thread) → **shared memory** (per block, programmer-managed) → **global** (HBM via L2/L1); plus constant and local (spilled registers).
- **Coalescing**: consecutive threads should touch consecutive addresses so a warp's loads combine into few transactions.
- Shared memory has **32 banks** of 4 bytes; threads in a warp hitting different addresses in the same bank serialise (**bank conflict**). Pad arrays to avoid it.
- Block size is a multiple of 32 (often 128–256). Occupancy is limited by registers and shared memory; **streams** let copies and kernels overlap.

**Must-know numbers and formulas**
- Global index: `i = blockIdx.x * blockDim.x + threadIdx.x`.
- Warp = 32 threads; max 1024 threads per block; 32 shared-memory banks × 4 B.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *What is memory coalescing?* — When the 32 threads of a warp access a contiguous, aligned range, the hardware merges them into a few wide transactions. Strided or scattered access wastes bandwidth.
2. *How do you avoid shared-memory bank conflicts in a transpose?* — Pad the tile: declare `tile[32][33]` instead of `[32][32]`, so elements in a column fall in different banks.
3. *How do you choose a block size?* — A multiple of 32, usually 128–256; check occupancy against register and shared-memory use, then tune by measurement.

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
- Q:: Formula for a thread's global 1D index? ;; A:: blockIdx.x * blockDim.x + threadIdx.x.
- Q:: What does __syncthreads() do? ;; A:: A barrier for all threads in a block; also makes their shared-memory writes visible to each other.
- Q:: What is local memory in CUDA? ;; A:: Per-thread memory that actually lives in global memory, used for register spills and large arrays: slow.
- Q:: What can share data within a block but not across blocks? ;; A:: Shared memory (and __syncthreads); blocks communicate only through global memory, atomics or cluster features.
- Q:: Why use multiple CUDA streams? ;; A:: Operations in different streams can overlap, e.g. a host-to-device copy with a kernel.
- Q:: How many shared-memory banks, and how wide? ;; A:: 32 banks, 4 bytes each (successive 32-bit words map to successive banks).

## You can now…
- [ ] TODO

## References
TODO
