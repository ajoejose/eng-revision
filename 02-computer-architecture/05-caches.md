---
title: "Caches"
tier: core
crash: 72h
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Caches

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** lines, mapping, associativity, replacement and write policies, 3C misses, cache-friendly loops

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
- Q:: What is a cache line and why does its size matter? ;; A:: The fixed-size block (typically 64 B) moved between cache levels; it sets the granularity of spatial locality and of false sharing.
- Q:: Name the 3 Cs of cache misses. ;; A:: Compulsory (first access), capacity (working set larger than the cache), conflict (too many lines mapping to one set).
- Q:: A 32 KB, 8-way cache with 64-B lines: how many sets, offset bits and index bits? ;; A:: 32768 ÷ (64 × 8) = 64 sets; 6 offset bits; 6 index bits.
- Q:: What does associativity trade off? ;; A:: Higher associativity reduces conflict misses but costs more comparators, power and lookup latency.
- Q:: Inclusive vs exclusive cache hierarchy? ;; A:: Inclusive: lower level holds a copy of everything above it (simple coherence, wastes capacity). Exclusive: a line lives in only one level (more effective capacity).
- Q:: What replacement policy do real caches use? ;; A:: Approximations of LRU such as tree pseudo-LRU, or adaptive policies like RRIP, because true LRU is too expensive at high associativity.
- Q:: How does tiling help caches? ;; A:: It shrinks the working set of the inner loops to fit in a cache level, so each fetched line is reused many times before eviction.

## You can now…
- [ ] TODO

## References
TODO
