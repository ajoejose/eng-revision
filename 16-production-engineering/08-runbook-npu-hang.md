---
title: "Runbook: debugging an NPU hang"
tier: brief
crash: 4w
roles: [runtime]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Runbook: debugging an NPU hang

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** lock deadlocks, DMA descriptor errors, traces

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- 1. **Confirm the hang** vs very slow progress: timeouts, driver logs (`dmesg`), runtime error codes.
- 2. **Check synchronisation**: every lock acquire has a matching release; producers and consumers agree on buffer counts and ObjectFIFO depths.
- 3. **Check data movement**: DMA buffer-descriptor lengths, strides and chaining; transfer sizes match what kernels consume.
- 4. **Trace**: core, DMA and lock events show which tile or channel is stuck and what it's waiting for.
- 5. **Reduce**: shrink the design (one tile, one buffer) until the hang disappears, then add back.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Most common causes of an AIE/NPU hang?* — Lock acquire/release mismatches (deadlock between producer and consumer), DMA descriptors with wrong lengths so a transfer never completes, and host and device disagreeing on buffer sizes.
2. *How do you find which tile is stuck?* — Event trace or status registers: look for cores waiting on locks and DMA channels not completing.
3. *Why reduce the design?* — To isolate the failing component quickly instead of reasoning about the whole graph.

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
- Q:: First log to check on Linux? ;; A:: dmesg (driver messages).
- Q:: What must match for every lock? ;; A:: Acquire and release counts and values.
- Q:: What DMA fields cause hangs if wrong? ;; A:: Lengths, strides, chaining.
- Q:: Tool to see what a tile waits on? ;; A:: Event trace.
- Q:: Debugging approach for large designs? ;; A:: Reduce until the hang disappears.

## You can now…
- [ ] TODO

## References
TODO
