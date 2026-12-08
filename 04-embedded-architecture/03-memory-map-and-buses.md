---
title: "Memory maps and on-chip buses"
tier: brief
crash: none
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Memory maps and on-chip buses

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** flash, SRAM, TCM, peripherals, XIP, AHB/APB/AXI, bus matrix, AXI IDs and ordering

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- An embedded **memory map** assigns address ranges to flash, SRAM, **TCM** (tightly coupled memory, single-cycle), peripherals and external memory.
- **XIP** (execute in place) runs code directly from flash.
- On-chip buses: **AHB** (high-performance), **APB** (simple peripherals), **AXI** (high-performance, separate channels, multiple outstanding transactions).
- A **bus matrix** lets several masters (CPU, DMA) access different slaves at once; arbitration decides conflicts.
- AXI uses **transaction IDs**: same-ID transactions stay ordered, different IDs may complete out of order.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *What is TCM and why use it?* — Tightly coupled memory next to the core with deterministic single-cycle access, used for ISRs and time-critical code and data.
2. *AXI vs APB?* — AXI: high-bandwidth, pipelined, multiple outstanding and out-of-order transactions. APB: simple, low-power register access for slow peripherals.
3. *Why can DMA and CPU run in parallel on an MCU?* — A bus matrix gives each master its own path to different memories, arbitrating only on conflicts.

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
- Q:: What is XIP? ;; A:: Executing code directly from flash without copying to RAM.
- Q:: How many AXI channels and what are they? ;; A:: Five: read address, read data, write address, write data, write response.
- Q:: What is AXI-Stream? ;; A:: A unidirectional streaming protocol without addresses, used for data flows (e.g. AI Engine streams).
- Q:: Why place peripherals in the memory map? ;; A:: So ordinary loads and stores access their registers.
- Q:: What guarantees ordering in AXI? ;; A:: Transactions with the same ID complete in order.

## You can now…
- [ ] TODO

## References
TODO
