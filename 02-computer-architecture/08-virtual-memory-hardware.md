---
title: "Virtual memory hardware"
tier: brief
crash: 4w
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Virtual memory hardware

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** MMU, page tables, TLB, page walks, TLB reach, huge pages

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
- Q:: What does the MMU do? ;; A:: Translates virtual to physical addresses and enforces permissions.
- Q:: How many page-table levels does x86-64 use? ;; A:: Four (five with LA57).
- Q:: Common huge page sizes on x86? ;; A:: 2 MB and 1 GB.
- Q:: What does an IOMMU translate? ;; A:: Device (DMA) addresses to physical addresses, with isolation.
- Q:: What is a page walk? ;; A:: Reading page-table entries level by level to find a translation.

## You can now…
- [ ] TODO

## References
TODO
