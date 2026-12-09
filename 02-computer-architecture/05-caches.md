---
title: "Caches"
tier: core
crash: 72h
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Caches

> **Prereqs:** [memory hierarchy (overview)](06-memory-hierarchy.md) can be read alongside · **Home of:** caches · **Used by:** [roofline](10-performance-models.md), [tiling](../15-kernels-hpc/02-tiling-and-blocking.md), [coherence](07-coherence-and-consistency.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Caches hold recently used memory in small, fast SRAM. The unit of transfer is a **cache line** (usually 64 B), so touching one byte brings in its neighbours.
- An address splits into **tag | set index | offset**. A line can live only in its set; **associativity** (ways per set) trades lookup cost against conflict misses.
- Misses come in three kinds (the 3 Cs): **compulsory** (first touch), **capacity** (working set too big), **conflict** (too many lines map to one set). Multicore adds **coherence** misses.
- Most CPUs use **write-back + write-allocate**: writes stay in the cache until the line is evicted.
- Code wins by exploiting **spatial locality** (unit-stride access) and **temporal locality** (reuse while resident): loop order and tiling are the main tools.

**Must-know numbers and formulas**
- Sets = cache size ÷ (line size × ways). Offset bits = log₂(line); index bits = log₂(sets).
- Typical per core: L1d 32–48 KB, ~4–5 cycles · L2 1–2 MB, ~12–15 cycles · shared L3 tens of MB, ~40–60 cycles · DRAM ~250–300 cycles.
- Power-of-two strides (e.g. walking a 1024-wide FP32 matrix by column = 4 KB stride) hit the same few sets → conflict misses.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Why is i-k-j faster than i-j-k for row-major matrix multiply?* — In i-j-k the inner loop walks B down a column with stride N, using one element per 64-B line. In i-k-j the inner loop walks B and C along rows at unit stride, so every byte of each fetched line is used.
2. *What is a conflict miss, and how do you fix one?* — A miss caused by too many hot lines mapping to the same set while the cache still has free space elsewhere. Fix by padding arrays (e.g. leading dimension N+16), changing the access order, or tiling.
3. *Write-back vs write-through?* — Write-through sends every write to the next level (simple, more traffic). Write-back marks the line dirty and writes it only on eviction (less traffic, needs dirty bits and coherence).

</details>
<!-- p0:end -->

---

## Why it exists

Main memory is about 100 times slower than the processor. Caches keep recently and nearby used data in small, fast SRAM, so most accesses hit. Almost every performance problem on CPUs (and many on GPUs) is a cache problem: loop order, data layout, tile sizes and false sharing are all about caches.

## Mental model

A desk, a shelf and a library. You keep what you're using on the desk (L1), recently used books on a shelf (L2/L3), and fetch from the library (DRAM) only when needed. Fetching a book also brings its neighbours on the same shelf section (a cache line), so reading related things together is cheap.

```
 address (64-bit) = | tag | set index | offset |
 32 KB, 8-way, 64 B lines → 64 sets → offset 6 bits, index 6 bits
 lookup: index selects a set → compare tag with 8 ways → hit or miss
```

**Where the analogy breaks:** caches decide what to keep automatically and can evict things you still need, especially when many addresses map to the same set.

## Core concepts

### 1. Lines and locality
Data moves in **cache lines** (64 B on most CPUs). **Spatial locality** (using neighbouring bytes) and **temporal locality** (reusing data soon) make caches effective.

### 2. Mapping and associativity
Direct-mapped (one place per line), set-associative (a few ways per set), fully associative (anywhere). Set index = (address ÷ line size) mod sets. Higher associativity reduces conflicts but costs power and latency.

### 3. Misses: the 3 Cs (+1)
**Compulsory** (first access), **capacity** (working set too big), **conflict** (too many lines in one set), plus **coherence** misses in multicore systems.

### 4. Policies
Replacement: approximations of LRU (pseudo-LRU, RRIP). Writes: **write-back** with write-allocate is typical (dirty lines written on eviction); write-through sends every write down.

### 5. Hierarchy
L1 (split instruction/data, ~32–48 KB, ~4–5 cycles), L2 (~1–2 MB per core, ~12–15 cycles), shared L3 (tens of MB, ~40–60 cycles), then DRAM. Inclusive vs exclusive designs differ in whether lower levels duplicate upper-level contents.

### 6. Writing cache-friendly code
Walk memory with unit stride in the innermost loop; reuse data while resident (tiling); avoid power-of-two strides that map to the same sets (pad); keep hot data compact (structure of arrays when only some fields are used); separate data written by different threads into different lines.

### Running example
The lab GEMM at N = 1024: the naive i-j-k loop walks B by column with a 4 KB stride. With 64 sets of 64 B lines in L1, addresses 4 KB apart map to the same set, so the column walk thrashes 8 ways and nearly every access misses: 0.25 GFLOP/s. Reordering to i-k-j and tiling at 64 brought it to 19.8 GFLOP/s.

### 🔬 P2: Deeper cache behaviour
Hardware prefetchers (stride, stream, spatial), non-temporal stores, cache partitioning (CAT), virtually indexed physically tagged L1s and aliasing limits, and miss-status holding registers (MSHRs) bounding memory-level parallelism.

## In my work

Prompts:
- AIE tiles have no caches. Which cache problems disappear and which become your responsibility (placement, reuse, conflicts in memory banks)?
- How would you explain the GEMM column-walk problem to someone who only knows scratchpads?

## Across the industry

| | CPU | GPU | AIE / TPU |
|---|---|---|---|
| L1 | per core, hardware-managed | per SM, shared with shared memory | none (scratchpad) |
| Last level | shared L3 | shared L2 | memory tiles / VMEM (software-managed) |

## Gotchas

- **Power-of-two leading dimensions** cause conflict misses.
- **Benchmarks that fit in cache** hide memory behaviour.
- **False sharing** between threads writing neighbouring variables.

## Recall
- Q:: What is a cache line and why does its size matter? ;; A:: The fixed-size block (typically 64 B) moved between cache levels; it sets the granularity of spatial locality and of false sharing.
- Q:: Name the 3 Cs of cache misses. ;; A:: Compulsory (first access), capacity (working set larger than the cache), conflict (too many lines mapping to one set).
- Q:: A 32 KB, 8-way cache with 64-B lines: how many sets, offset bits and index bits? ;; A:: 32768 ÷ (64 × 8) = 64 sets; 6 offset bits; 6 index bits.
- Q:: What does associativity trade off? ;; A:: Higher associativity reduces conflict misses but costs more comparators, power and lookup latency.
- Q:: Inclusive vs exclusive cache hierarchy? ;; A:: Inclusive: lower level holds a copy of everything above it (simple coherence, wastes capacity). Exclusive: a line lives in only one level (more effective capacity).
- Q:: What replacement policy do real caches use? ;; A:: Approximations of LRU such as tree pseudo-LRU, or adaptive policies like RRIP, because true LRU is too expensive at high associativity.
- Q:: How does tiling help caches? ;; A:: It shrinks the working set of the inner loops to fit in a cache level, so each fetched line is reused many times before eviction.

## You can now…
- [ ] Split an address into tag, index and offset for a given cache.
- [ ] Classify misses with the 3 Cs.
- [ ] Explain write-back vs write-through and associativity trade-offs.
- [ ] Explain the naive GEMM's conflict misses and how to fix them.

## References
- Hennessy & Patterson, *Computer Architecture*, chapter 2 and appendix B.
- U. Drepper, *What Every Programmer Should Know About Memory*, 2007.
- Intel/Arm optimisation manuals: cache sizes and latencies.
