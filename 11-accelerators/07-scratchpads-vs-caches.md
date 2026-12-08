---
title: "Scratchpads vs caches"
tier: brief
crash: 4w
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Scratchpads vs caches

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** software-managed vs hardware-managed memory, explicit data movement

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- **Caches** are hardware-managed: they decide what to keep using addresses and replacement policies; easy to program, less predictable.
- **Scratchpads** are software-managed SRAM: the program or compiler explicitly moves data in and out (DMA); predictable and efficient, harder to program.
- GPUs have both (shared memory + L1/L2); TPUs and AIE rely mostly on scratchpads.
- Scratchpads avoid tag storage and coherence overhead and allow perfect double buffering.
- The compiler's job on scratchpad machines: choose tiles, allocate buffers, schedule DMA.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Why do accelerators prefer scratchpads?* — Predictable latency, no tag or coherence overhead, and explicit control to overlap data movement with compute for known access patterns.
2. *Downside of scratchpads?* — Software must manage every transfer and allocation; mistakes cause stalls or wrong data, and irregular access is hard.
3. *What is GPU shared memory in these terms?* — A software-managed scratchpad per SM, alongside hardware-managed L1/L2 caches.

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
- Q:: Who decides what's in a cache? ;; A:: Hardware.
- Q:: Who decides what's in a scratchpad? ;; A:: Software (programmer or compiler).
- Q:: How is data moved into a scratchpad? ;; A:: Explicit loads or DMA.
- Q:: Which needs tag storage? ;; A:: Caches.
- Q:: AIE's on-tile memory is a? ;; A:: Scratchpad.

## You can now…
- [ ] TODO

## References
TODO
