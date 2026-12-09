---
title: "I/O, interrupts and DMA"
tier: core
crash: 1w
roles: [runtime, kernel]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# I/O, interrupts and DMA

> **Prereqs:** [memory hierarchy](06-memory-hierarchy.md), [OS basics](../03-os/01-os-basics.md) can be read alongside · **Home of:** interrupts and DMA basics · **Used by:** [device drivers](../03-os/11-device-drivers.md), [caches, DMA and coherence in SoCs](../04-embedded-architecture/06-caches-dma-coherence.md), [data movement](../15-kernels-hpc/04-data-movement.md)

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

Processors talk to devices (NICs, SSDs, GPUs, NPUs) through memory-mapped registers, learn about events through interrupts, and move bulk data with DMA engines instead of copying it themselves. Every accelerator stack, from a Linux driver to an AIE design, is built on these three mechanisms, so they're the base for the OS, embedded and accelerator sections.

## Mental model

A hotel front desk. Guests' rooms have phones (registers) the desk can call. Guests can ring the desk when they need something (interrupts) instead of the desk calling every room repeatedly (polling). For moving luggage, the desk calls porters (DMA engines) with a job sheet (descriptor) and goes back to other work.

```
 CPU ──writes MMIO registers──► device (start DMA, address = desc list)
 device DMA ──reads/writes──► system memory (buffers described by descriptors)
 device ──interrupt──► CPU → driver handler → acknowledge, wake waiting thread
```

**Where the analogy breaks:** porters (DMA) might not see the latest version of a guest's luggage if it's still on the desk (CPU cache) unless the desk puts it out first (cache flush), on systems without hardware coherence.

## Core concepts

### 1. Memory-mapped I/O (MMIO)
Device registers appear at physical addresses. Loads and stores to them have side effects, so they must be uncached, not reordered, and not optimised away (`volatile` accessors in C, `readl`/`writel` in Linux).

### 2. Polling vs interrupts
Polling repeatedly checks a status register: low latency, wastes CPU. Interrupts signal the CPU asynchronously: efficient, but each costs a context switch into a handler. High-rate devices combine them (interrupt to wake, then poll a batch).

### 3. DMA
A DMA engine copies between memory and a device (or memory to memory) without the CPU. Software programs **descriptors**: source/destination addresses, length, strides, flags, and a pointer to the next descriptor. **Scatter-gather** chains descriptors over non-contiguous buffers. Completion is signalled by an interrupt or a status word in memory.

### 4. DMA and caches
If the system isn't coherent for that device, software must clean (write back) caches before the device reads, and invalidate before the CPU reads data the device wrote. Buffers should be cache-line aligned. Coherent interconnects (PCIe snooping on x86, ACE/ACP ports) handle this in hardware.

### 5. Address translation for devices
Devices use bus/IOVA addresses; an **IOMMU** translates them to physical memory with isolation. Drivers map buffers for DMA through the kernel's DMA API ([device drivers](../03-os/11-device-drivers.md)).

### Running example
Offloading one GEMM tile to an accelerator: the driver pins and maps the A, B and C buffers, writes descriptor addresses into the device's registers (MMIO), rings a doorbell register, the device's DMA reads A and B, computes, writes C, and raises an interrupt; the driver acknowledges it and wakes the waiting process.

### 🔬 P2: Deeper I/O topics
MSI/MSI-X interrupts as memory writes, interrupt affinity and moderation, doorbell batching, PCIe ordering rules and posted writes, and DMA engines with multi-dimensional addressing (as in AIE buffer descriptors).

## In my work

Prompts:
- Map each concept here to XDNA: MMIO, doorbells, command buffers, DMA (host side) and buffer descriptors (inside the array).
- What breaks if a host buffer used by the NPU isn't pinned?

## Across the industry

| Mechanism | PC / server | Embedded SoC | AIE |
|---|---|---|---|
| Registers | PCIe BARs | memory-mapped peripherals | configuration via CDO/transactions |
| Events | MSI-X interrupts | GIC/NVIC interrupts | locks, events, host interrupts |
| Bulk data | device DMA, coherent | DMA + cache maintenance | shim/mem/tile DMAs with BDs |

## Gotchas

- **Cached or reordered MMIO accesses.**
- **Missing cache maintenance** around DMA on non-coherent systems.
- **Unaligned DMA buffers** sharing cache lines with other data.
- **Forgetting to acknowledge interrupts** (they re-fire).

## Recall
- Q:: What is memory-mapped I/O? ;; A:: Accessing device registers through ordinary load/store instructions at reserved physical addresses.
- Q:: What does an interrupt handler do first? ;; A:: Acknowledges the device and does minimal work, deferring the rest.
- Q:: What is scatter-gather DMA? ;; A:: DMA over a list of non-contiguous buffers described by chained descriptors.
- Q:: Why must MMIO accesses not be cached or reordered? ;; A:: Each access has side effects on the device and must happen exactly, in order.
- Q:: How does an accelerator overlap I/O and compute? ;; A:: Double buffering: DMA fills one buffer while compute uses the other.

## You can now…
- [ ] Explain MMIO and why its accesses are special.
- [ ] Compare polling and interrupts.
- [ ] Explain DMA descriptors and scatter-gather.
- [ ] Explain cache maintenance around DMA and what an IOMMU does.

## References
- J. Corbet, A. Rubini, G. Kroah-Hartman, *Linux Device Drivers* (3rd ed.), chapters on I/O and DMA.
- Linux kernel documentation: Dynamic DMA mapping guide.
- Hennessy & Patterson, *Computer Organization and Design*, I/O chapter.
