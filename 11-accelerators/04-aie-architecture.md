---
title: "AI Engine architecture"
tier: core
crash: 72h
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# AI Engine architecture

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** AIE vs AIE-ML/AIE2: VLIW vector core, local memory (32 vs 64 KB), locks (binary vs counting semaphores), streams, cascade, memory tiles (AIE-ML and later), shim tiles

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- The **AI Engine array** is a 2D grid of tiles. Each **compute tile** has a VLIW SIMD vector processor, program memory, local data memory and its own DMA.
- There are **no hardware caches**: data moves explicitly by DMA and stream switches, and the compiler decides placement and schedule at build time.
- Tiles exchange data through **shared memory with neighbours**, an **AXI-Stream switch network**, and **cascade** connections that pass accumulators directly between adjacent cores.
- **Locks** synchronise producers and consumers of a buffer (binary on first-generation AIE, counting semaphores on AIE-ML), which is how ping-pong double buffering works.
- **AIE-ML** (AIE2: VEK280, XDNA) adds **memory tiles** (larger shared buffers) and focuses on int8/int4/bf16; **shim tiles** connect the array to the NoC, PL and DDR.

**Must-know numbers and formulas**
- Local data memory per tile: 32 KB (AIE) vs 64 KB (AIE-ML); memory tile 512 KB (AIE-ML) *(verify against AM009/AM020)*.
- Program memory per tile: 16 KB *(verify)*.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *How does data get from DDR to a compute tile on AIE-ML?* — Shim tile DMA reads DDR → memory tile (stage, reshape, broadcast) → stream or DMA into compute tile local memory; results go back the same way. Each hop is programmed with buffer descriptors.
2. *How is an AIE tile different from a GPU SM?* — One VLIW core instead of many warps; no caches; latency hidden by compiler-scheduled DMA and double buffering, not by warp switching; placement and routing fixed at compile time.
3. *What do locks and ping-pong buffers achieve?* — Two buffers per operand: the DMA fills one while the core computes on the other. Locks make the consumer wait until a buffer is full and the producer wait until it's free, so transfer overlaps compute safely.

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
- Q:: What's inside an AIE compute tile? ;; A:: A VLIW SIMD vector processor, program memory, local data memory, a DMA engine, locks and a stream switch port.
- Q:: What is the cascade interface used for? ;; A:: Passing wide accumulator values directly from one core to the next, e.g. to split a long reduction across tiles.
- Q:: What do memory tiles add in AIE-ML? ;; A:: Larger on-array shared buffers for staging, reshaping and broadcasting data, reducing trips to DDR.
- Q:: What does a shim tile do? ;; A:: Interfaces the array with the rest of the system (NoC/DDR, programmable logic) through DMA and stream connections.
- Q:: Why does AIE need explicit data movement? ;; A:: It has no caches, so local memory is a software-managed scratchpad; DMA programs and buffer descriptors decide what is where and when.
- Q:: Lock behaviour difference between AIE and AIE-ML? ;; A:: First-generation AIE uses binary acquire/release locks with a value; AIE-ML uses counting semaphore locks *(verify)*.

## You can now…
- [ ] TODO

## References
TODO
