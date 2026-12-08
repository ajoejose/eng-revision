---
title: "Data movement and double buffering"
tier: core
crash: 72h
roles: [kernel]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Data movement and double buffering

> **Prereqs:** [I/O, interrupts and DMA](../02-computer-architecture/11-io-interrupts-dma.md), [tiling](02-tiling-and-blocking.md), [tensor layouts](../01-foundations/07-tensors-and-layouts.md) · **Home of:** double buffering, packing, async copies · **Used by:** [GEMM capstone](12-gemm-naive-to-peak.md), [FlashAttention](09-attention-and-flashattention.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Fast kernels **overlap data movement with compute**: time ≈ max(transfer, compute) instead of transfer + compute.
- **Double buffering**: two buffers per operand, loading the next tile while computing on the current one; deeper multi-buffering hides longer latency.
- **Layout and packing**: rearrange data so the inner loop reads contiguously and matches the vector or matrix unit's shape (e.g. packed panels in BLAS, blocked layouts).
- GPU async copies: **cp.async** (Ampere) copies global → shared without registers; **TMA** (Hopper) moves whole tiles with one instruction and an mbarrier.
- AIE: DMA with **buffer descriptor (BD) chains** and locks implements ping-pong buffers between memory tiles and compute tiles.

**Must-know numbers and formulas**
- With double buffering, per-tile time ≈ max(t_load, t_compute); without it, t_load + t_compute.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Explain double buffering.* — Allocate two buffers. While the core computes on buffer A, the DMA or async copy fills buffer B; then they swap. Synchronisation (locks, barriers) ensures you never compute on a buffer that is still loading.
2. *Why pack matrices before a GEMM micro-kernel?* — So the micro-kernel reads A and B panels contiguously in exactly the order it consumes them, giving unit-stride loads, no TLB or cache-conflict problems, and aligned vector loads.
3. *What does TMA add over cp.async?* — One thread issues a whole multi-dimensional tile copy described by a tensor descriptor; the hardware does the address generation and signals completion via an mbarrier, freeing threads for compute.

</details>
<!-- p0:end -->

---

## Why it exists

Even a perfectly tiled kernel waits if it loads a tile, computes on it, and only then loads the next: compute units sit idle during every transfer. Accelerators also have software-managed memories, so nothing arrives unless the program moves it. Overlapping transfers with compute, and arranging data so transfers are efficient, is what separates a kernel at 40% of peak from one at 85%.

## Mental model

A restaurant with one cook and one runner. If the runner waits until the cook finishes a dish before fetching the next ingredients, the cook waits too. With two trays, the runner fills one while the cook uses the other, and they swap: the cook never waits as long as fetching is no slower than cooking.

```
 Without overlap:  [load 0][compute 0][load 1][compute 1][load 2][compute 2]
 Double buffered:  [load 0][load 1   ][load 2   ][load 3   ]
                           [compute 0][compute 1][compute 2][compute 3]
                   time per tile ≈ max(load, compute) instead of load + compute
```

**Where the analogy breaks:** in hardware the "runner" (DMA, async copy engine) has its own bandwidth limits and latencies, and sometimes you need three or more trays (deeper pipelines) when fetching takes longer than one dish.

## Core concepts

### 1. Double (and multi-) buffering
Two buffers per operand: compute on buffer A while buffer B is filled, then swap. Synchronisation guarantees you never compute on a buffer that is still loading or overwrite one still in use: locks on AIE, barriers or mbarriers on GPUs, DMA completion flags elsewhere. If load latency exceeds one tile's compute time, use more stages (num_stages in Triton, multi-stage pipelines in CUTLASS).

### 2. Layout and packing
Fast transfers and inner loops need contiguous, aligned data in the order it's consumed. **Packing** copies A and B panels into that order once (BLAS), and **blocked layouts** store data that way permanently (e.g. NCHW16c, tiled weight formats). Packing costs one pass over memory, so it pays when data is reused (weights, large GEMMs) and can be done ahead of time for constants.

### 3. Asynchronous copies on GPUs
- **cp.async** (Ampere+): copies global → shared memory without going through registers; threads issue copies, commit groups and wait for older groups, which is how multi-stage pipelines are built.
- **TMA** (Hopper+): one thread issues a whole multi-dimensional tile copy described by a tensor descriptor; the hardware generates addresses and signals completion on an mbarrier, leaving other warps free for math (the basis of warp specialisation).

### 4. DMA on AIE
Each tile, memory tile and shim tile has DMA engines driven by **buffer descriptors (BDs)**: address, length, multi-dimensional strides, and lock actions to perform before and after. Chaining BDs (BD0 → BD1 → BD0…) with locks implements ping-pong buffers. Memory-tile DMAs can reshape (transpose, tile) data on the fly, which replaces a separate packing step.

### 5. The overlap rule
Per-tile time ≈ max(t_transfer, t_compute) when overlapped. If transfer is larger, the kernel is still bandwidth-bound: raise reuse (bigger tiles) or reduce bytes (narrower types). If compute is larger, the overlap has fully hidden data movement.

### 🔬 P2: Advanced movement
- **Warp specialisation:** producer warps only issue TMA copies, consumer warps only compute, coordinated by mbarriers (FlashAttention-3, CUTLASS Hopper kernels).
- **Swizzled shared-memory layouts** avoid bank conflicts for tensor-core loads.
- **Multicast:** one load delivered to several consumers (TMA multicast in clusters; memory-tile broadcast on AIE).

## In my work

Most AIE kernel performance work is data-movement work: BD chains, lock protocols, memory-tile reshaping and broadcast. Prompts:
- Draw the lock sequence for a two-buffer producer/consumer between a memory tile DMA and a compute tile.
- When does a memory-tile reshape save more than it costs?

## Across the industry

| | CPU | NVIDIA Ampere | NVIDIA Hopper | TPU | AIE-ML |
|---|---|---|---|---|---|
| Mover | prefetchers + packing | cp.async | TMA | compiler-scheduled DMA | DMA + BDs |
| Sync | none needed (caches) | cp.async groups + barriers | mbarriers | compiler-inserted | locks |
| Reshape during move | packing copy | software | TMA tensor descriptors | compiler layout | memory-tile DMA strides |

## Gotchas

- **Forgetting the second buffer in capacity planning.**
- **Missing synchronisation** gives races that pass tests at small sizes and fail at large ones.
- **Packing every call** for data that could be packed once (constant weights).
- **Assuming overlap hides everything:** if transfer time exceeds compute time, you're still bandwidth-bound.

## Recall
- Q:: Time per tile with and without double buffering? ;; A:: With: about max(load, compute). Without: load + compute.
- Q:: What is a buffer descriptor on AIE? ;; A:: A DMA configuration record (address, length, strides, lock actions, next BD) that the DMA engine executes; chaining BDs implements ping-pong.
- Q:: What does cp.async do? ;; A:: Asynchronously copies from global to shared memory, bypassing registers, with commit/wait groups for synchronisation.
- Q:: Why does layout matter for vector units? ;; A:: Vector loads need contiguous, aligned data; a mismatched layout needs gathers or shuffles that waste bandwidth and instructions.
- Q:: When is deeper than double buffering useful? ;; A:: When transfer latency is longer than one tile's compute time, so more tiles must be in flight (multi-stage pipelines).

## You can now…
- [ ] Explain double buffering and the max(load, compute) rule.
- [ ] Say when packing pays off and when to pack ahead of time.
- [ ] Describe cp.async, TMA and AIE buffer descriptors.
- [ ] Write the synchronisation steps for a two-buffer producer/consumer.

## References
- NVIDIA CUDA Programming Guide: asynchronous data copies and the Tensor Memory Accelerator.
- AMD AM020, *AI Engine-ML Architecture Manual*: DMA, buffer descriptors and locks.
- J. Shah et al., *FlashAttention-3*, 2024 (warp specialisation with TMA).
