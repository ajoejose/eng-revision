---
title: "Memory management"
tier: brief
crash: 4w
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Memory management

> **Prereqs:** [OS basics](01-os-basics.md), [virtual memory hardware](../02-computer-architecture/08-virtual-memory-hardware.md) · **Home of:** OS memory management and allocators · **Used by:** [virtual memory](07-virtual-memory.md), [system data structures](../07-dsa/14-system-data-structures.md)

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
Every process needs memory that looks private, contiguous and large, on a machine where physical memory is shared, fragmented and limited. The OS provides the illusion with paging; user-space allocators turn big kernel-provided regions into the small objects programs ask for.

## Mental model
```
high  ┌ stack (grows down) ┐
      │ mmap region: shared libs, mmap'd files, large malloc blocks, thread stacks
      │ heap (grows up via brk)
      │ .bss / .data
low   └ .text ┘
```
`malloc` → allocator → (sometimes) kernel via `brk`/`mmap` → page tables populated lazily on first touch (page fault).

## Core concepts
- **Paging**: fixed 4 KB pages (also 2 MB/1 GB huge pages); virtual page → physical frame; no external fragmentation of physical memory.
- **Multi-level page tables**: 4 levels on x86-64 (48-bit VA); only the parts covering used regions exist.
- **Demand paging**: `mmap`/`malloc` reserve address space; physical frames arrive on first touch. **Overcommit**: Linux allows more allocation than RAM; the OOM killer handles the fallout.
- **Allocators**: glibc ptmalloc (arenas per thread group, bins by size, `brk` for small, `mmap` above ~128 KB threshold), **jemalloc** and **tcmalloc**/**mimalloc** (per-thread/per-CPU caches, size classes, less fragmentation). Custom: arena/bump allocators, pools for fixed-size objects.
- **Fragmentation**: internal (rounding up to size classes) vs external (free space in unusable pieces). Long-running servers fight external fragmentation with size-class allocators.
- **Useful calls**: `mmap` (anonymous or file-backed, `MAP_SHARED/PRIVATE`), `munmap`, `mprotect`, `madvise` (`MADV_DONTNEED`, `MADV_HUGEPAGE`), `mlock` (pin pages, needed for DMA and RT).
- **Pinned memory** for devices: DMA requires physical pages that won't move or be swapped; drivers pin user buffers or allocate DMA-able memory themselves.

## In my work
NPU buffers are allocated through the driver (XRT buffer objects) so they are pinned and mapped for the device; host code then maps them into its address space. Allocating these per inference is expensive (syscalls, pinning, IOMMU mapping), so runtimes pool and reuse buffers, which is the device-memory version of a size-class allocator.

## Across the industry
| Allocator | Used by |
|---|---|
| ptmalloc (glibc) | default on Linux |
| jemalloc | FreeBSD, Meta services, Rust (historically) |
| tcmalloc | Google services |
| PyTorch CUDA caching allocator | block pools per stream to avoid cudaMalloc |
| LLVM BumpPtrAllocator | IR objects, freed all at once |

## Gotchas
- Touching memory, not allocating it, is when RSS grows and page faults happen.
- Freed memory often isn't returned to the OS; RSS stays high.
- `malloc` in a signal handler or real-time loop is unsafe/unbounded.

## Recall
- Q:: What is a page? ;; A:: A fixed-size unit of virtual memory (commonly 4 KB).
- Q:: Main regions of a process address space? ;; A:: Text (code), data/bss, heap, mmap regions, stack(s).
- Q:: Why use jemalloc or tcmalloc? ;; A:: Per-thread caches reduce lock contention and fragmentation in multithreaded programs.
- Q:: What does free() usually do with memory? ;; A:: Returns it to the allocator's free lists; large mmap'd blocks may go back to the OS.
- Q:: What is a memory arena? ;; A:: A region from which an allocator serves blocks, often one per thread or size class.

## You can now…
- [ ] Draw a process address space and say where each allocation lands
- [ ] Explain demand paging, overcommit and the OOM killer
- [ ] Compare ptmalloc, jemalloc/tcmalloc and arena allocators

## References
- OSTEP chapters 13–23
- Drepper, What Every Programmer Should Know About Memory
- jemalloc and tcmalloc design documents
