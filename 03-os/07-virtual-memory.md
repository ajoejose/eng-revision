---
title: "Virtual memory"
tier: core
crash: 1w
roles: [runtime, kernel]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Virtual memory

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** demand paging, page faults, replacement, thrashing, mmap, pinned memory, IOMMU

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
- Q:: What is demand paging? ;; A:: Allocating and mapping pages only on first access.
- Q:: What does mmap of a file do? ;; A:: Maps file pages into memory so loads and stores access the file through the page cache.
- Q:: How do you pin memory in user space? ;; A:: mlock, or through a driver API (e.g. cudaHostAlloc, XRT buffer objects).
- Q:: What does an IOMMU provide? ;; A:: Address translation and isolation for device DMA.
- Q:: Why does first-touch matter on NUMA? ;; A:: The page is allocated on the node of the thread that touches it first.

## You can now…
- [ ] TODO

## References
TODO
