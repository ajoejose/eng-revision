---
title: "Memory maps and on-chip buses"
tier: brief
crash: none
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Memory maps and on-chip buses

> **Prereqs:** [MCU, MPU and SoC](01-mcu-mpu-soc.md) · **Home of:** memory maps and on-chip buses · **Used by:** [MMIO and ISRs](../05-embedded-software/02-mmio-and-isrs.md), [startup and linker scripts](../05-embedded-software/03-startup-and-linker-scripts.md), [interconnects](../02-computer-architecture/12-interconnects.md)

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
On embedded systems, everything (code, data, peripheral registers, external memory) lives at a fixed address in one map. Linker scripts, drivers, DMA setup and debugging all depend on reading it. The buses behind it decide what can access what, at what speed and in which order.

## Mental model
```
Cortex-M style map (simplified):
0x0000_0000  code: flash (XIP) / ITCM
0x2000_0000  SRAM (DTCM on some parts)
0x4000_0000  peripherals (APB/AHB registers)
0x6000_0000  external memory (FMC, QSPI)
0xE000_0000  system: NVIC, SysTick, debug
masters (CPU I/D, DMA1, DMA2, Ethernet) ─▶ bus matrix ─▶ slaves (flash, SRAMs, AHB/APB bridges)
```

## Core concepts
- **Regions**: flash (non-volatile, slower, wait states), SRAM (several banks), **TCM** (tightly coupled to the core, single-cycle, no cache; ITCM/DTCM), peripherals (memory-mapped registers), external memory (QSPI flash, SDRAM via FMC), system control space.
- **XIP**: execute directly from flash (internal or QSPI); caches/prefetch buffers hide wait states; time-critical code can be copied to RAM/TCM.
- **AMBA buses**:
  - **APB**: simple, low-power, one transfer at a time; peripheral registers.
  - **AHB**: pipelined, bursts, single outstanding transaction per master; MCU main bus.
  - **AXI4**: five independent channels (AR, R, AW, W, B), bursts up to 256 beats, multiple outstanding transactions, out-of-order completion across IDs; high-performance SoCs.
  - **AXI4-Lite** (single-beat register access), **AXI4-Stream** (data streams, no address: TDATA, TVALID/TREADY handshake, TLAST).
- **Ordering**: AXI transactions with the same ID complete in order; different IDs may reorder. Masters that need ordering use one ID or wait for responses.
- **Bus matrix / interconnect**: concurrent paths between different master–slave pairs; arbitration (round robin, priority) on conflicts; bandwidth contention between CPU and DMA when they hit the same SRAM bank.
- **Bridges** convert between AXI/AHB/APB and clock domains.

## In my work
Versal's PS uses AXI throughout; PL kernels talk to memory via AXI4 masters through the NoC, take control through AXI4-Lite registers, and feed AIE through AXI4-Stream. AIE stream switches themselves follow stream semantics (data with handshakes, no addresses), while AIE DMAs address local memory via buffer descriptors.

## Across the industry
| Bus | Where |
|---|---|
| APB/AHB | MCUs (STM32, nRF) |
| AXI4 / AXI-Stream | Zynq/Versal PL, most SoC IP |
| ACE / CHI | coherent CPU clusters and interconnects |
| Wishbone, TileLink | open-source cores (TileLink in RISC-V Rocket/Chipyard) |

## Gotchas
- DMA into DTCM may be impossible on some parts (not on the DMA's bus); check the matrix diagram.
- AXI ID reuse assumptions break when an interconnect remaps IDs.
- Two masters hammering one SRAM bank stall each other; split buffers across banks.

## Recall
- Q:: What is XIP? ;; A:: Executing code directly from flash without copying to RAM.
- Q:: How many AXI channels and what are they? ;; A:: Five: read address, read data, write address, write data, write response.
- Q:: What is AXI-Stream? ;; A:: A unidirectional streaming protocol without addresses, used for data flows (e.g. AI Engine streams).
- Q:: Why place peripherals in the memory map? ;; A:: So ordinary loads and stores access their registers.
- Q:: What guarantees ordering in AXI? ;; A:: Transactions with the same ID complete in order.

## You can now…
- [ ] Read an MCU memory map and place code, data and buffers correctly
- [ ] Compare APB, AHB, AXI4, AXI4-Lite and AXI4-Stream
- [ ] Explain AXI ordering by transaction ID

## References
- Arm AMBA specifications (APB, AHB, AXI, AXI-Stream)
- STM32 reference manuals: memory map and bus matrix chapters
- AMD Vivado AXI Reference Guide (UG1037)
