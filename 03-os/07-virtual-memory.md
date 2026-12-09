---
title: "Virtual memory"
tier: core
crash: 1w
roles: [runtime, kernel]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Virtual memory

> **Prereqs:** [memory management](06-memory-management.md), [virtual memory hardware](../02-computer-architecture/08-virtual-memory-hardware.md) · **Home of:** virtual memory (OS view), pinned memory, IOMMU · **Used by:** [device drivers](11-device-drivers.md), [LLM serving (paged KV)](../10-dl-fundamentals/10-llm-serving-systems.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- **Demand paging**: pages are mapped only when first touched; the access causes a **page fault** and the kernel fills it in.
- Minor fault: the page is in memory, just not mapped. Major fault: it must be read from disk. Too many faults → **thrashing**.
- Replacement policies (approximate LRU, clock) choose which pages to evict under memory pressure.
- `mmap` maps files or anonymous memory into the address space; **pinned (locked) memory** can't be swapped or moved, which DMA needs.
- The **IOMMU** gives devices their own virtual addresses with isolation, so the driver maps buffers for DMA.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Why do accelerators need pinned memory?* — DMA uses physical (or IOMMU) addresses programmed in advance; if the OS moved or swapped the page mid-transfer, the device would read or write the wrong memory.
2. *Minor vs major page fault?* — Minor: page is in RAM (e.g. first touch of zeroed memory, shared page) and only needs mapping. Major: data must be read from storage.
3. *What is thrashing?* — The working set exceeds memory, so the system spends its time paging instead of running.

</details>
<!-- p0:end -->

---

## Why it exists

Virtual memory gives each process its own address space, protects processes from each other, lets memory be allocated lazily, and lets files and devices be mapped into memory. For accelerator work it matters because devices need stable physical memory for DMA (pinned buffers, IOMMU mappings), and because ideas like paging reappear in ML systems (paged KV caches).

## Mental model

A hotel's room directory. Guests (processes) use room numbers from their own booking (virtual addresses); the front desk (MMU + page tables) maps them to real rooms (physical frames). Rooms are only prepared when a guest first arrives (demand paging), and rarely used guests can be moved to an annex (swap). Some guests, like conference equipment (DMA buffers), must stay in a fixed room (pinned).

```
 access virtual address → TLB hit? → physical address
                        → TLB miss → page-table walk → present? → fill TLB
                                                   → not present → page fault
                                                       → kernel: allocate / read from disk / map file
```

**Where the analogy breaks:** several processes can share the same physical room (shared libraries, copy-on-write pages) under different numbers.

## Core concepts

### 1. Demand paging and page faults
Pages are mapped on first touch. **Minor faults** only need mapping (zeroed page, page already in page cache); **major faults** read from storage. Faults cost microseconds (minor) to milliseconds (major).

### 2. Replacement and thrashing
When memory is full, the kernel reclaims pages (approximate LRU, clock algorithms, active/inactive lists). If the working set exceeds memory, the system thrashes: most time goes to paging.

### 3. mmap
Maps files (through the page cache) or anonymous memory into the address space. Shared mappings allow inter-process sharing; drivers implement `mmap` to expose device memory or buffers to user space.

### 4. Pinned (locked) memory
Pages that can't be swapped or migrated (`mlock`, driver pinning via `get_user_pages`/`pin_user_pages`). Required for DMA because the device uses addresses programmed in advance. Accelerator runtimes allocate pinned host buffers (e.g. `cudaHostAlloc`, XRT buffer objects) for fast, safe transfers.

### 5. IOMMU
Translates device addresses (IOVAs) to physical addresses with per-device page tables, providing isolation (a device can only touch mapped buffers) and letting scattered physical pages look contiguous to the device. Shared virtual addressing (SVA/PASID) lets devices use process virtual addresses directly.

### 6. Huge pages
2 MB / 1 GB pages reduce TLB misses and page-table overhead for large buffers (transparent huge pages, hugetlbfs).

### Running example
An LLM runtime allocating KV cache: virtual memory lets it reserve large address ranges and commit physical pages lazily; paged attention applies the same idea at the application level (block tables mapping logical KV blocks to physical blocks). For NPU transfers, input and output buffers are pinned and mapped through the IOMMU so the device's DMA sees them.

### 🔬 P2: Deeper VM topics
NUMA balancing and page migration, memory cgroups and the OOM killer, userfaultfd, HMM (heterogeneous memory management) for device-shared address spaces, and unified memory on GPUs.

## In my work

Prompts:
- Trace what happens to a user-space buffer from allocation to NPU DMA: pinning, IOMMU mapping, and unmapping.
- Why might first-touch page faults distort a benchmark of an accelerator pipeline?

## Across the industry

| Concept | CPU OS | GPUs | ML systems |
|---|---|---|---|
| Paging | page tables + TLB | GPU MMU, unified memory with faults | paged KV cache (vLLM) |
| Pinning | mlock, pin_user_pages | cudaHostAlloc / page-locked memory | pinned staging buffers |
| Device translation | IOMMU | GPU page tables, ATS/PRI | — |

## Gotchas

- **Timing first-touch page faults** as kernel or transfer time.
- **DMA from unpinned memory.**
- **Pinning too much memory**, starving the rest of the system.

## Recall
- Q:: What is demand paging? ;; A:: Allocating and mapping pages only on first access.
- Q:: What does mmap of a file do? ;; A:: Maps file pages into memory so loads and stores access the file through the page cache.
- Q:: How do you pin memory in user space? ;; A:: mlock, or through a driver API (e.g. cudaHostAlloc, XRT buffer objects).
- Q:: What does an IOMMU provide? ;; A:: Address translation and isolation for device DMA.
- Q:: Why does first-touch matter on NUMA? ;; A:: The page is allocated on the node of the thread that touches it first.

## You can now…
- [ ] Explain demand paging and minor vs major faults.
- [ ] Explain mmap and what drivers use it for.
- [ ] Explain pinned memory and why DMA needs it.
- [ ] Explain what an IOMMU does and why it matters for accelerators.

## References
- R. Arpaci-Dusseau, A. Arpaci-Dusseau, *Operating Systems: Three Easy Pieces*, virtualisation chapters.
- Linux kernel documentation: memory management, IOMMU, pin_user_pages.
- M. Gorman, *Understanding the Linux Virtual Memory Manager*.
