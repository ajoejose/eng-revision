---
title: "Pipelining"
tier: brief
crash: 4w
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Pipelining

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** stages, structural/data/control hazards, forwarding, stalls, CPI

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Pipelining overlaps instructions like an assembly line: classic 5 stages are fetch, decode, execute, memory, write-back.
- Ideal throughput: one instruction per cycle (CPI = 1) even though each takes several cycles.
- **Hazards** break the flow: **structural** (resource conflict), **data** (needs a result not ready yet), **control** (branch target unknown).
- Fixes: **forwarding/bypassing** results between stages, **stalls** (bubbles), and branch prediction for control hazards.
- Deeper pipelines allow higher clocks but raise the cost of mispredictions and stalls.

**Must-know numbers and formulas**
- CPI = 1 + stall cycles per instruction; time = instructions × CPI ÷ frequency.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Name the three hazard types with examples.* — Structural: two instructions need one memory port. Data: an add uses a load's result next cycle. Control: the next fetch address depends on a branch.
2. *What does forwarding do?* — Sends a result directly from a later pipeline stage to an earlier one that needs it, avoiding a wait for write-back.
3. *Why not pipeline infinitely deep?* — Register overhead per stage, and more costly flushes on mispredictions and hazards.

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
- Q:: Five classic pipeline stages? ;; A:: Fetch, decode, execute, memory, write-back.
- Q:: What is a pipeline bubble? ;; A:: An empty slot inserted by a stall.
- Q:: Load-use hazard? ;; A:: An instruction uses a value loaded by the previous instruction, which isn't ready even with forwarding, needing a one-cycle stall.
- Q:: Performance equation? ;; A:: Time = instruction count × CPI × clock period.
- Q:: How are control hazards reduced? ;; A:: Branch prediction and speculative execution.

## You can now…
- [ ] TODO

## References
TODO
