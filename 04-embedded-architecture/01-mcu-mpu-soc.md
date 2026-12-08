---
title: "MCUs, application processors and SoCs"
tier: brief
crash: none
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# MCUs, application processors and SoCs

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** classes of embedded processors, where NPUs sit in an SoC (note: MPU also means memory protection unit)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- **Microcontrollers (MCUs)**: CPU + flash + SRAM + peripherals on one chip, no MMU, run bare metal or an RTOS (STM32, ESP32).
- **Application processors** have an MMU and run Linux; an **SoC** integrates them with GPU, NPU, DSP, memory controllers and I/O.
- Note: "MPU" means **microprocessor unit** here, but **memory protection unit** in the Cortex-M context.
- In phones and laptops the NPU sits beside the CPU and GPU on the SoC, sharing system memory.
- Choice depends on cost, power, real-time needs and software (Linux vs RTOS).

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *MCU vs application processor?* — An MCU has on-chip memory, no MMU and runs bare metal or an RTOS with real-time behaviour; an application processor has an MMU, external DRAM and runs Linux.
2. *Where does an NPU live in a laptop SoC?* — On the same die or package as CPU and GPU, sharing the memory controller and system memory.
3. *What does MPU mean?* — Either microprocessor unit or memory protection unit, depending on context.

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
- Q:: Does a typical MCU have an MMU? ;; A:: No (often an MPU instead).
- Q:: Example MCUs? ;; A:: STM32, ESP32, nRF52.
- Q:: What is an SoC? ;; A:: A system on chip: processors, accelerators, memory controllers and I/O on one chip.
- Q:: Why run an RTOS on an MCU? ;; A:: Determinism and a small footprint.
- Q:: What memory does an NPU in a client SoC use? ;; A:: Shared system DRAM (e.g. LPDDR) plus its own on-chip SRAM.

## You can now…
- [ ] TODO

## References
TODO
