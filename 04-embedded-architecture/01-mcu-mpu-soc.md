---
title: "MCUs, application processors and SoCs"
tier: brief
crash: none
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# MCUs, application processors and SoCs

> **Prereqs:** [ISA](../02-computer-architecture/01-isa.md) · **Home of:** classes of embedded processors · **Used by:** [Arm Cortex family](02-arm-cortex-family.md), [heterogeneous SoC](08-heterogeneous-soc.md), [RTOS](../03-os/12-rtos.md)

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
"Embedded" spans a $1 sensor chip to a phone SoC. Choosing the processor class decides the OS (none, RTOS, Linux), the toolchain, the memory model and how ML can run on it.

## Mental model
```
MCU            CPU + flash + SRAM + peripherals, no MMU, bare metal/RTOS      (STM32, ESP32, nRF52)
MPU/AP         CPU with MMU + external DRAM, runs Linux                       (i.MX, Raspberry Pi SoC)
SoC            APs + GPU + NPU + DSP + ISP + memory controllers + I/O         (phone, laptop, Versal)
```
"MPU" also means memory protection unit (Cortex-M); context decides.

## Core concepts
- **MCU**: kB–MB of on-chip flash and SRAM, MHz to a few hundred MHz, µA–mA sleep currents, deterministic interrupt latency; peripherals (timers, ADC, UART, SPI, I2C, CAN); often an MPU for protection. Examples: STM32 (Cortex-M), ESP32 (Xtensa/RISC-V, Wi-Fi/BLE), nRF52 (BLE).
- **Microprocessor / application processor**: MMU, caches, external DRAM, runs Linux/Android; boots through a bootloader chain.
- **SoC**: everything above plus accelerators on one die; shared DRAM; power domains per block.
- **Where ML runs**:
| Class | ML engine | Typical models |
|---|---|---|
| MCU | CPU with DSP/Helium, micro-NPU (Arm Ethos-U) | keyword spotting, tiny vision (TFLite Micro, CMSIS-NN) |
| AP SoC | NPU, GPU, DSP | vision, speech, small LLMs |
| Adaptive SoC (Versal) | AIE array + PL | high-throughput vision, signal processing + ML |
- **Selection criteria**: cost, power (battery life), real-time needs, memory footprint, software ecosystem (Linux drivers, RTOS), safety certification.

## In my work
Earlier STM32/ESP32 work (FreeRTOS, BLE/MQTT) sits at the MCU end; Versal VEK280 and Ryzen AI sit at the SoC end. The common thread is the same question at different scales: what runs where, how data moves between engines, and what the memory budget allows.

## Across the industry
| Vendor | MCU | SoC with NPU |
|---|---|---|
| ST / NXP / Renesas | STM32, i.MX RT, RA | i.MX 8M Plus / i.MX 95 (NPU) |
| Arm IP | Cortex-M + Ethos-U | Cortex-A + Ethos-N/Mali |
| AMD | — | Versal AI Edge, Ryzen AI |
| Qualcomm / Apple | — | Snapdragon (Hexagon), A/M-series (ANE) |

## Gotchas
- "No MMU" means no virtual memory, no process isolation: a stray pointer can corrupt anything.
- Flash wait states can make code running from flash much slower than the clock suggests (use caches/ART accelerators or TCM).
- MCU RAM in kB constrains model size more than compute does.

## Recall
- Q:: Does a typical MCU have an MMU? ;; A:: No (often an MPU instead).
- Q:: Example MCUs? ;; A:: STM32, ESP32, nRF52.
- Q:: What is an SoC? ;; A:: A system on chip: processors, accelerators, memory controllers and I/O on one chip.
- Q:: Why run an RTOS on an MCU? ;; A:: Determinism and a small footprint.
- Q:: What memory does an NPU in a client SoC use? ;; A:: Shared system DRAM (e.g. LPDDR) plus its own on-chip SRAM.

## You can now…
- [ ] Classify MCU vs application processor vs SoC with examples
- [ ] Say where ML runs in each class and with which tools
- [ ] Choose a processor class from cost, power and real-time requirements

## References
- Joseph Yiu, *The Definitive Guide to Arm Cortex-M3 and Cortex-M4 Processors*
- Arm Ethos-U documentation
- TensorFlow Lite Micro documentation
