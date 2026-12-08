---
title: "Interrupt controllers"
tier: brief
crash: none
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Interrupt controllers

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** NVIC (vector table, priorities, tail-chaining) vs GIC (no per-IRQ vector table; SGI/PPI/SPI/LPI, ITS)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Cortex-M uses the **NVIC**: a **vector table** of handler addresses, programmable priorities, nesting, and hardware stacking of registers.
- NVIC optimisations: **tail-chaining** (go straight to the next pending ISR) and **late arrival** (switch to a higher-priority ISR during stacking).
- Cortex-A uses the **GIC**: there's no per-IRQ vector table; the core takes the IRQ exception and the handler reads the interrupt ID from the GIC (IAR) and later writes end-of-interrupt.
- GIC interrupt types: **SGI** (software, between cores), **PPI** (private per core), **SPI** (shared peripherals), **LPI** (message-based, via the ITS).
- Latency matters: keep ISRs short, set priorities carefully, defer work.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *NVIC vs GIC dispatch?* — NVIC jumps directly to a handler from the vector table; with the GIC the core enters a common IRQ handler that reads the interrupt ID from the GIC and dispatches in software.
2. *What is tail-chaining?* — When an ISR ends with another pending, the NVIC skips restoring and re-saving context and goes straight to the next handler.
3. *What are SGIs used for?* — Inter-processor interrupts between cores.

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
- Q:: What does the Cortex-M vector table hold? ;; A:: The initial stack pointer and handler addresses for each exception and interrupt.
- Q:: Which GIC interrupt type handles shared peripherals? ;; A:: SPI (shared peripheral interrupt).
- Q:: What is an ITS in GICv3? ;; A:: The interrupt translation service that maps message-based interrupts (LPIs, e.g. MSI) to targets.
- Q:: Why keep ISRs short? ;; A:: They block lower-priority interrupts and add latency.
- Q:: What registers does Cortex-M stack automatically on exception entry? ;; A:: R0–R3, R12, LR, PC and xPSR.

## You can now…
- [ ] TODO

## References
TODO
