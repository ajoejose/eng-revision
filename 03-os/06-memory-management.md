---
title: "Memory management"
tier: brief
crash: 4w
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Memory management

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** address spaces, paging, multi-level page tables, fragmentation, how malloc works (brk, mmap, arenas)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Each process sees a private **virtual address space**; the kernel maps it to physical pages through page tables (hardware details: [02/08](../02-computer-architecture/08-virtual-memory-hardware.md)).
- **Paging** splits memory into fixed-size pages (4 KB), avoiding external fragmentation; **multi-level page tables** keep the table small for sparse address spaces.
- The address space holds code, data, heap, memory mappings and stacks.
- `malloc` manages the heap: small blocks come from arenas grown with `brk`/`sbrk`, large ones from `mmap`; allocators like jemalloc and tcmalloc reduce contention and fragmentation.
- Fragmentation: **internal** (wasted space inside a block) vs **external** (free space split into unusable pieces).

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *How does malloc get memory from the OS?* — It grows the heap with brk/sbrk for small allocations and uses mmap for large ones, then carves blocks out of those regions.
2. *Why multi-level page tables?* — A flat table for a 48-bit space would be huge; levels allocate table pages only for regions actually used.
3. *Internal vs external fragmentation?* — Internal: wasted space inside allocated blocks due to rounding. External: enough total free memory, but not contiguous.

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
- Q:: What is a page? ;; A:: A fixed-size unit of virtual memory (commonly 4 KB).
- Q:: Main regions of a process address space? ;; A:: Text (code), data/bss, heap, mmap regions, stack(s).
- Q:: Why use jemalloc or tcmalloc? ;; A:: Per-thread caches reduce lock contention and fragmentation in multithreaded programs.
- Q:: What does free() usually do with memory? ;; A:: Returns it to the allocator's free lists; large mmap'd blocks may go back to the OS.
- Q:: What is a memory arena? ;; A:: A region from which an allocator serves blocks, often one per thread or size class.

## You can now…
- [ ] TODO

## References
TODO
