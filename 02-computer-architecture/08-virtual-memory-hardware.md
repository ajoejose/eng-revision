---
title: "Virtual memory hardware"
tier: brief
crash: 4w
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Virtual memory hardware

> **Prereqs:** [caches](05-caches.md) · **Home of:** MMU, TLB and page walks · **Used by:** [OS memory management](../03-os/06-memory-management.md), [virtual memory](../03-os/07-virtual-memory.md), [caches, DMA and coherence](../04-embedded-architecture/06-caches-dma-coherence.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- The **MMU** translates virtual addresses to physical ones using **page tables** (multi-level trees; 4 levels on x86-64).
- The **TLB** caches recent translations; a TLB miss triggers a page walk (several memory accesses).
- **TLB reach** = entries × page size; large working sets with 4 KB pages overflow it.
- **Huge pages** (2 MB, 1 GB) cut TLB misses and page-walk cost for big buffers.
- Devices use an **IOMMU** for the same translation on DMA.

**Must-know numbers and formulas**
- 4 KB pages × 1536 L2 TLB entries ≈ 6 MB reach; with 2 MB pages ≈ 3 GB.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Why do huge pages speed up large workloads?* — Each TLB entry covers 512× more memory, so far fewer TLB misses and page walks.
2. *What happens on a TLB miss?* — Hardware (or software on some ISAs) walks the page tables to find the translation, then fills the TLB.
3. *What is TLB reach?* — The total memory the TLB can map at once: entries × page size.

</details>
<!-- p0:end -->

---

<!-- brief page: keep the 2-minute box plus short, complete basics. Drop sections that don't apply. -->

## Why it exists
Virtual memory gives isolation and flexible allocation, but every load and store needs a translation. The hardware (MMU, TLB, page-walk caches) makes that nearly free on hits; misses are a hidden performance cost for large working sets, and devices need the same machinery (IOMMU) for DMA.

## Mental model
```
VA ─▶ TLB hit? ─yes─▶ PA ─▶ cache/memory
        │ no
        ▼
     page walk: CR3/TTBR → L4 → L3 → L2 → L1 entry   (up to 4 memory reads, often cached)
        ▼
     fill TLB, retry       (no valid entry → page fault → OS)
```

## Core concepts
- **x86-64 4-level paging**: 48-bit VA split 9+9+9+9 bits of table indices + 12-bit page offset; each table is one 4 KB page of 512 entries. 5-level (LA57) for 57-bit VA.
- **Page-table entry**: physical frame number + bits: present, writable, user, accessed, dirty, NX (no-execute), cacheability/memory type.
- **TLB**: small, fast cache of translations; split L1 I/D TLBs (tens of entries) and a larger unified L2 TLB (~1–3K entries). ASIDs/PCIDs tag entries so context switches needn't flush.
- **TLB reach** = entries × page size: 1536 × 4 KB ≈ 6 MB; with 2 MB pages ≈ 3 GB. Random access over large arrays (embeddings, hash tables) thrashes the TLB with 4 KB pages.
- **Huge pages**: 2 MB/1 GB on x86, 64 KB/2 MB/1 GB on Arm (with 4 KB granule); Linux THP (transparent) or explicit hugetlbfs.
- **Page-walk caches** keep upper-level entries; walks then often need just one memory access.
- **Virtually indexed, physically tagged L1** caches overlap translation with cache lookup.
- **IOMMU / SMMU**: translate device DMA addresses with per-device page tables; give isolation (a device can only touch mapped memory) and let devices use scattered physical pages as contiguous.

## In my work
Accelerator buffers are mapped through the IOMMU so the NPU sees contiguous device addresses; mapping costs (IOMMU page-table updates, TLB invalidations) are why runtimes reuse buffers. On the host side, huge pages help large weight arrays used by reference implementations.

## Across the industry
| Platform | Translation feature |
|---|---|
| x86-64 | 4/5-level tables, PCID, 2 MB/1 GB pages |
| Arm64 | 4/16/64 KB granules, ASIDs, SMMU for devices |
| NVIDIA GPUs | GPU MMU with large pages, unified memory faults |
| AMD GPUs/NPUs | GPU VM / IOMMU (AMD-Vi), SVA (shared virtual addressing) |

## Gotchas
- TLB misses don't show as cache misses; check `dTLB-load-misses` in perf.
- THP can add latency spikes (compaction) in latency-sensitive services.
- Changing a mapping needs TLB shootdowns across cores (IPIs), costly at scale.

## Recall
- Q:: What does the MMU do? ;; A:: Translates virtual to physical addresses and enforces permissions.
- Q:: How many page-table levels does x86-64 use? ;; A:: Four (five with LA57).
- Q:: Common huge page sizes on x86? ;; A:: 2 MB and 1 GB.
- Q:: What does an IOMMU translate? ;; A:: Device (DMA) addresses to physical addresses, with isolation.
- Q:: What is a page walk? ;; A:: Reading page-table entries level by level to find a translation.

## You can now…
- [ ] Walk a virtual address through 4-level page tables
- [ ] Compute TLB reach and when huge pages help
- [ ] Explain what an IOMMU does for DMA

## References
- Intel SDM Vol. 3, chapter 4 (Paging)
- Arm ARM: VMSAv8-64
- OSTEP chapters 18–20
- Linux kernel documentation: Transparent Hugepage Support
