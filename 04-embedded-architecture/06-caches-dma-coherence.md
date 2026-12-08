---
title: "Caches, DMA and coherence in SoCs"
tier: brief
crash: 4w
roles: [runtime, kernel]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Caches, DMA and coherence in SoCs

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** cache clean/invalidate for DMA, DMB/DSB/ISB barriers, memory attributes, ACE/ACP ports, SMMU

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
- Q:: What does 'clean' mean for a cache line? ;; A:: Write a dirty line back to memory, keeping it valid.
- Q:: What does 'invalidate' mean? ;; A:: Discard the cached copy so the next read fetches from memory.
- Q:: What is the SMMU? ;; A:: Arm's system MMU (IOMMU) for device address translation and isolation.
- Q:: What does ACP provide? ;; A:: A coherent port for an accelerator to access memory through the CPU cache hierarchy.
- Q:: Device vs normal memory attribute? ;; A:: Device memory isn't cached or speculatively accessed and keeps strict ordering; normal memory allows caching and reordering.

## You can now…
- [ ] TODO

## References
TODO
