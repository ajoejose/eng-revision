---
title: "I/O, interrupts and DMA"
tier: core
crash: 1w
roles: [runtime, kernel]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# I/O, interrupts and DMA

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** memory-mapped I/O, polling vs interrupts, what an interrupt is, DMA engines, descriptors, cache coherence of DMA

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Devices are controlled through **memory-mapped I/O**: device registers appear at physical addresses; reads and writes there talk to hardware.
- The CPU learns about events by **polling** (checking a status register) or **interrupts** (the device signals, the CPU runs a handler).
- **DMA** lets a device or DMA engine copy data to and from memory without the CPU; software programs **descriptors** (address, length, next).
- DMA and caches can disagree: on non-coherent systems software must **flush** caches before a device reads and **invalidate** before the CPU reads device-written data.
- Accelerators are fed by DMA; overlapping DMA with compute (double buffering) is the core performance trick.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Polling vs interrupts?* — Polling wastes CPU but has low latency for frequent events; interrupts free the CPU but add per-event overhead. High-rate devices often mix both (NAPI).
2. *Why does DMA need cache maintenance on some systems?* — Without hardware coherence, the device reads stale memory (CPU data still in cache) or the CPU reads stale cache lines after the device writes.
3. *What is a DMA descriptor?* — A memory record telling the DMA engine source, destination, length and what to do next (chain to another descriptor, raise an interrupt).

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
- Q:: What is memory-mapped I/O? ;; A:: Accessing device registers through ordinary load/store instructions at reserved physical addresses.
- Q:: What does an interrupt handler do first? ;; A:: Acknowledges the device and does minimal work, deferring the rest.
- Q:: What is scatter-gather DMA? ;; A:: DMA over a list of non-contiguous buffers described by chained descriptors.
- Q:: Why must MMIO accesses not be cached or reordered? ;; A:: Each access has side effects on the device and must happen exactly, in order.
- Q:: How does an accelerator overlap I/O and compute? ;; A:: Double buffering: DMA fills one buffer while compute uses the other.

## You can now…
- [ ] TODO

## References
TODO
