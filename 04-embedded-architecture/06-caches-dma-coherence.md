---
title: "Caches, DMA and coherence in SoCs"
tier: brief
crash: 4w
roles: [runtime, kernel]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Caches, DMA and coherence in SoCs

> **Prereqs:** [caches](../02-computer-architecture/05-caches.md), [coherence and consistency](../02-computer-architecture/07-coherence-and-consistency.md), [I/O, interrupts and DMA](../02-computer-architecture/11-io-interrupts-dma.md) · **Home of:** cache maintenance and barriers for DMA · **Used by:** [MMIO and ISRs](../05-embedded-software/02-mmio-and-isrs.md), [heterogeneous SoC](08-heterogeneous-soc.md), [device drivers](../03-os/11-device-drivers.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- On SoCs without hardware coherence, CPU caches and DMA disagree unless software does **cache maintenance**.
- Before a device **reads** a buffer: **clean** (write back) the CPU's dirty lines. Before the CPU **reads** device-written data: **invalidate** its stale lines. Align buffers to cache lines.
- **Barriers**: DMB orders memory accesses, DSB waits for them to complete, ISB flushes the pipeline (e.g. after changing system registers).
- Hardware coherence options: **ACE/ACP** ports let accelerators snoop or allocate into CPU caches; the **SMMU** translates device addresses (Arm's IOMMU).
- Memory attributes (normal vs device, cacheable vs not) change ordering and caching rules.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *What cache operations surround a DMA transfer?* — Clean before the device reads CPU-written data; invalidate before the CPU reads device-written data (and avoid touching the buffer meanwhile).
2. *DMB vs DSB vs ISB?* — DMB: orders memory accesses around it. DSB: also waits until they complete. ISB: flushes the pipeline so later instructions see the new context.
3. *Why align DMA buffers to cache lines?* — Otherwise invalidating a shared line can destroy unrelated CPU data in the same line.

</details>
<!-- p0:end -->

---

<!-- brief page: keep the 2-minute box plus short, complete basics. Drop sections that don't apply. -->

## Why it exists
CPU caches and DMA engines both access memory, but on many SoCs the DMA doesn't look in the CPU's cache. Without explicit maintenance, the device reads stale memory or the CPU reads stale cache. These bugs are intermittent and depend on timing and cache state, which makes them notoriously hard to find.

## Mental model
```
CPU writes buffer → data sits dirty in cache → DMA reads DRAM → device sees OLD data      (need CLEAN before DMA reads)
Device writes DRAM → CPU cache still holds old line → CPU reads OLD data                 (need INVALIDATE before CPU reads)
```

## Core concepts
- **Clean** (write back dirty lines, keep valid) before handing a buffer to a device to read (to-device / `DMA_TO_DEVICE`).
- **Invalidate** (drop cached lines) before the CPU reads data a device wrote (`DMA_FROM_DEVICE`); do it after the DMA completes (and often before starting, to avoid dirty lines being evicted on top of incoming data).
- **Clean + invalidate** for bidirectional buffers.
- **Cache-line alignment**: buffers must start and end on line boundaries (64 B typical); otherwise invalidating a shared line destroys a neighbour's data.
- **Linux DMA API**: `dma_alloc_coherent` (uncached or coherent memory), streaming `dma_map_single`/`dma_sync_single_for_cpu/device`; the API does the right maintenance per platform.
- **Barriers (Arm)**: **DMB** orders memory accesses before/after it; **DSB** waits until prior accesses complete (e.g. before telling a device to start); **ISB** flushes the pipeline so later instructions see changed system state. Typical: write descriptor → DSB → write doorbell register.
- **Memory types**: Normal (cacheable, reorderable, speculative) vs Device (nGnRnE etc.: no caching, no speculation, ordered); MMIO must be Device memory.
- **Hardware coherence**: **ACE/CHI** interconnects let masters snoop caches; **ACP** (accelerator coherency port) lets a device read/write through the CPU's L2; I/O-coherent ports (ACE-Lite) make device reads see CPU caches. Coherence costs bandwidth and power, so many accelerators use non-coherent paths for bulk data.
- **SMMU**: translation and isolation for device addresses (see [virtual memory hardware](../02-computer-architecture/08-virtual-memory-hardware.md)).

## In my work
On Versal, PL accelerators and the AIE array exchange data with Arm-side buffers through the NoC and DDR; XRT's buffer objects and `sync` calls (`bo.sync(XCL_BO_SYNC_BO_TO_DEVICE)`) are exactly clean/invalidate operations. Forgetting a sync gives "first run correct, second run stale" bugs.

## Across the industry
| Platform | Coherence approach |
|---|---|
| Zynq/Versal | HP (non-coherent) vs HPC/ACE-Lite (I/O-coherent) ports, ACP |
| x86 + PCIe devices | DMA is snooped by default (coherent) |
| Phone SoCs | mix of I/O-coherent and non-coherent masters per engine |
| GPUs/NPUs in SoCs | coherent for small control data, non-coherent bulk transfers |

## Gotchas
- Invalidate on an unaligned buffer corrupts adjacent variables.
- Speculative prefetch can pull lines back into the cache during the DMA; invalidate after completion too.
- `volatile` doesn't do cache maintenance or ordering for normal memory.

## Recall
- Q:: What does 'clean' mean for a cache line? ;; A:: Write a dirty line back to memory, keeping it valid.
- Q:: What does 'invalidate' mean? ;; A:: Discard the cached copy so the next read fetches from memory.
- Q:: What is the SMMU? ;; A:: Arm's system MMU (IOMMU) for device address translation and isolation.
- Q:: What does ACP provide? ;; A:: A coherent port for an accelerator to access memory through the CPU cache hierarchy.
- Q:: Device vs normal memory attribute? ;; A:: Device memory isn't cached or speculatively accessed and keeps strict ordering; normal memory allows caching and reordering.

## You can now…
- [ ] Say when to clean, invalidate or both for each DMA direction
- [ ] Place DMB/DSB/ISB correctly in a descriptor-then-doorbell sequence
- [ ] Choose coherent vs non-coherent ports for a data path

## References
- Arm Architecture Reference Manual: cache maintenance and barriers
- Linux kernel documentation: DMA API (DMA-API-HOWTO)
- AMD Zynq UltraScale+ TRM (UG1085): coherency
- XRT documentation: buffer objects and sync
