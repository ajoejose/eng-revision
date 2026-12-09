---
title: "Scratchpads vs caches"
tier: brief
crash: 4w
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Scratchpads vs caches

> **Prereqs:** [caches](../02-computer-architecture/05-caches.md), [memory hierarchy](../02-computer-architecture/06-memory-hierarchy.md) · **Home of:** scratchpads vs caches · **Used by:** [AIE architecture](04-aie-architecture.md), [data movement](../15-kernels-hpc/04-data-movement.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- **Caches** are hardware-managed: they decide what to keep using addresses and replacement policies; easy to program, less predictable.
- **Scratchpads** are software-managed SRAM: the program or compiler explicitly moves data in and out (DMA); predictable and efficient, harder to program.
- GPUs have both (shared memory + L1/L2); TPUs and AIE rely mostly on scratchpads.
- Scratchpads avoid tag storage and coherence overhead and allow perfect double buffering.
- The compiler's job on scratchpad machines: choose tiles, allocate buffers, schedule DMA.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Why do accelerators prefer scratchpads?* — Predictable latency, no tag or coherence overhead, and explicit control to overlap data movement with compute for known access patterns.
2. *Downside of scratchpads?* — Software must manage every transfer and allocation; mistakes cause stalls or wrong data, and irregular access is hard.
3. *What is GPU shared memory in these terms?* — A software-managed scratchpad per SM, alongside hardware-managed L1/L2 caches.

</details>
<!-- p0:end -->

---

<!-- brief page: keep the 2-minute box plus short, complete basics. Drop sections that don't apply. -->

## Why it exists
Every accelerator must decide who controls on-chip memory. Caches let hardware guess; scratchpads make software decide. That one choice shapes the programming model, the compiler's job and the chip's efficiency.

## Mental model
```
cache:      load addr → tag check → hit (fast) | miss (fetch line, evict something)  — hardware decides
scratchpad: DMA copies tile A into buffer 0 → compute reads buffer 0 → software decides when and what
```
A cache is an automatic, best-guess scratchpad; a scratchpad is a cache whose policy is your program.

## Core concepts
| | Cache | Scratchpad |
|---|---|---|
| Managed by | hardware (tags, replacement, coherence) | software (compiler, programmer) |
| Area/energy | tag arrays, comparators, coherence logic | just SRAM + DMA |
| Timing | variable (hits/misses) | deterministic |
| Programming | easy, works for irregular access | hard, needs known access patterns |
| Overlap | prefetchers, out-of-order | explicit double buffering with DMA |

- **Double buffering**: while compute uses buffer 0, DMA fills buffer 1; swap. Hides transfer time if compute time ≥ transfer time.
- **Tiling** sizes are chosen so all live buffers (×2 for double buffering) fit the scratchpad.
- **Hybrid**: GPUs have shared memory (scratchpad) plus L1/L2 caches; Hopper's TMA and Ampere's `cp.async` are DMA-like into shared memory. TPU v4 added CMEM (128 MiB) in front of HBM.
- **Coherence**: scratchpads avoid it; data ownership is explicit (and synchronisation via locks/barriers).

## In my work
AIE is scratchpad-only: 64 KB data memory per AIE-ML tile and 512 KB per memory tile, all filled by DMAs described by buffer descriptors, with locks for producer/consumer handoff. The compiler (or IRON designer) does what a cache would: decide what stays on-chip, for how long, and when to move it. That's the core of NPU kernel and compiler work.

## Across the industry
| Chip | On-chip memory model |
|---|---|
| CPU | caches (L1/L2/L3), hardware prefetch |
| NVIDIA / AMD GPU | shared memory/LDS (scratchpad) + L1/L2 caches |
| TPU | VMEM scratchpad (+ CMEM on v4), compiler-managed |
| AIE / XDNA | local + memory-tile scratchpads, DMA + locks |
| Cerebras | 48 KB SRAM per core, no cache |

## Gotchas
- Scratchpad code breaks silently when a tile no longer fits after a shape change; check budgets at compile time.
- Double buffering doubles memory use; it may force smaller tiles and lower reuse.
- Caches still thrash with bad access patterns (conflict misses); "automatic" isn't "optimal".

## Recall
- Q:: Who decides what's in a cache? ;; A:: Hardware.
- Q:: Who decides what's in a scratchpad? ;; A:: Software (programmer or compiler).
- Q:: How is data moved into a scratchpad? ;; A:: Explicit loads or DMA.
- Q:: Which needs tag storage? ;; A:: Caches.
- Q:: AIE's on-tile memory is a? ;; A:: Scratchpad.

## You can now…
- [ ] Compare caches and scratchpads on control, cost, timing and programmability
- [ ] Explain double buffering and when it hides transfers
- [ ] Size tiles for a scratchpad budget

## References
- Banakar et al., Scratchpad Memory: A Design Alternative for Cache On-chip Memory (CODES 2002)
- AMD AM020 (AIE-ML architecture manual)
- NVIDIA Hopper tuning guide: TMA and shared memory
