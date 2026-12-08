---
title: "Register allocation"
tier: core
crash: 1w
roles: [compiler]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Register allocation

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** graph colouring theory, linear scan, LLVM's greedy allocator, spilling, coalescing, rematerialisation

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Assign the unlimited virtual registers to the few physical ones; values that don't fit are **spilled** to memory.
- **Graph colouring** (Chaitin–Briggs): build an interference graph, colour with k registers, spill when colouring fails.
- **Linear scan** walks live intervals in order: fast, used in JITs.
- LLVM's default **greedy** allocator assigns live ranges by priority and splits them to reduce spills.
- Related: **coalescing** removes copies by merging live ranges; **rematerialisation** recomputes cheap values instead of reloading them.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *What is a spill and why is it costly?* — Storing a value to the stack and reloading it later because no register is free; it adds memory traffic in hot code.
2. *Graph colouring vs linear scan?* — Colouring gives better allocations but is slower; linear scan is fast and good enough for JITs.
3. *What is rematerialisation?* — Recomputing a cheap value (like a constant or address) where it's needed instead of spilling and reloading it.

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
- Q:: What makes two values interfere? ;; A:: They're live at the same time.
- Q:: LLVM's default allocator? ;; A:: Greedy.
- Q:: What does coalescing do? ;; A:: Merges live ranges connected by a copy so the copy disappears.
- Q:: What is register pressure? ;; A:: How many values are live at once compared with available registers.
- Q:: Why split live ranges? ;; A:: So only part of a range spills.

## You can now…
- [ ] TODO

## References
TODO
