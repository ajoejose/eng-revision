---
title: "Data movement and double buffering"
tier: core
crash: 72h
roles: [kernel]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Data movement and double buffering

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** layouts, packing, double buffering, async copies (cp.async, TMA), AIE ping-pong and BD chains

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
- Q:: Time per tile with and without double buffering? ;; A:: With: about max(load, compute). Without: load + compute.
- Q:: What is a buffer descriptor on AIE? ;; A:: A DMA configuration record (address, length, strides, lock actions, next BD) that the DMA engine executes; chaining BDs implements ping-pong.
- Q:: What does cp.async do? ;; A:: Asynchronously copies from global to shared memory, bypassing registers, with commit/wait groups for synchronisation.
- Q:: Why does layout matter for vector units? ;; A:: Vector loads need contiguous, aligned data; a mismatched layout needs gathers or shuffles that waste bandwidth and instructions.
- Q:: When is deeper than double buffering useful? ;; A:: When transfer latency is longer than one tile's compute time, so more tiles must be in flight (multi-stage pipelines).

## You can now…
- [ ] TODO

## References
TODO
