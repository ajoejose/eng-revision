---
title: "Embedded debugging"
tier: brief
crash: none
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Embedded debugging

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** JTAG/SWD, OpenOCD, hardware breakpoints, HardFault triage

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Microcontrollers are debugged through **JTAG** or **SWD** probes (J-Link, ST-Link, CMSIS-DAP) with **OpenOCD** or vendor servers bridging to gdb.
- Hardware breakpoints are few (e.g. 4–8 on Cortex-M); flash code can't take software breakpoints.
- **HardFault triage** on Cortex-M: read the stacked PC and LR from the exception frame and the fault status registers (CFSR, HFSR, MMFAR, BFAR).
- Trace and logging: SWO/ITM printf, RTT, or GPIO toggles with a logic analyser for timing.
- On Linux-capable SoCs (Versal Arm cores), use gdbserver or JTAG via the vendor debugger.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *How do you find where a HardFault happened?* — In the fault handler, read the stacked exception frame (PC at fault, LR) and decode CFSR/HFSR (and BFAR/MMFAR addresses) to see the cause.
2. *Why are hardware breakpoints limited?* — They're comparator registers in the debug unit, and code in flash can't be patched with breakpoint instructions.
3. *How do you measure ISR timing without a debugger stopping it?* — Toggle a GPIO on entry and exit and measure with a logic analyser or scope.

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
- Q:: SWD vs JTAG? ;; A:: SWD is Arm's 2-wire debug interface; JTAG is the 4–5-wire standard.
- Q:: What does OpenOCD do? ;; A:: Bridges a debug probe to gdb and flashes targets.
- Q:: Which register explains a Cortex-M fault cause? ;; A:: CFSR (configurable fault status register).
- Q:: What is SWO? ;; A:: Serial wire output for trace and printf over the debug port.
- Q:: Low-overhead logging on Cortex-M? ;; A:: SEGGER RTT or ITM via SWO.

## You can now…
- [ ] TODO

## References
TODO
