---
title: "Interrupt controllers"
tier: brief
crash: none
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Interrupt controllers

> **Prereqs:** [Arm Cortex family](02-arm-cortex-family.md), [I/O, interrupts and DMA](../02-computer-architecture/11-io-interrupts-dma.md) · **Home of:** NVIC and GIC · **Used by:** [MMIO and ISRs](../05-embedded-software/02-mmio-and-isrs.md), [RTOS](../03-os/12-rtos.md), [device drivers](../03-os/11-device-drivers.md)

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
Interrupts are how hardware gets the CPU's attention: a timer tick, a received byte, a finished DMA, an NPU completion. The interrupt controller decides which interrupt runs, when, on which core and with what latency. NVIC and GIC are the two you meet on Arm.

## Mental model
```
NVIC (Cortex-M): IRQ n → priority check → hardware stacks R0–R3, R12, LR, PC, xPSR → jump to vector_table[16 + n]
GIC  (Cortex-A): IRQ → distributor (routing, priority) → CPU interface → core takes IRQ exception
                 → handler reads IAR to get the ID → dispatches → writes EOIR
```

## Core concepts
**NVIC**
- **Vector table**: entry 0 = initial MSP, then Reset, NMI, HardFault, … SysTick, then device IRQs; relocatable via VTOR.
- **Priorities**: lower number = higher priority; priority grouping splits preemption priority and sub-priority; `BASEPRI`/`PRIMASK` mask interrupts.
- **Automatic stacking** of caller-saved registers means ISRs can be normal C functions. **Tail-chaining**: back-to-back ISRs skip unstack/restack. **Late arrival**: a higher-priority IRQ arriving during stacking takes over.
- Latency: ~12 cycles to the first ISR instruction on Cortex-M3/M4 (zero-wait-state memory).

**GIC (v2/v3/v4)**
- **Distributor** (global config, routing of SPIs), **redistributors** (per-core, GICv3), **CPU interface** (system registers in GICv3).
- Interrupt types: **SGI** 0–15 (software-generated, inter-processor), **PPI** 16–31 (per-core private: timers, PMU), **SPI** 32–1019 (shared peripherals), **LPI** 8192+ (message-based, configured in memory tables, translated by the **ITS** from MSI writes, used for PCIe devices).
- Flow: acknowledge (IAR) → handle → end of interrupt (EOIR); priority masking (PMR); group 0/1 for secure/non-secure (FIQ vs IRQ).
- Linux abstracts it with `irq_domain` and `request_irq()`; threaded IRQs move work out of hard-IRQ context.

**Design rules**: keep ISRs short (acknowledge, capture data, defer work to a task/bottom half), choose priorities by deadline, protect shared data (disable interrupts briefly or use atomics), never block in an ISR.

## In my work
On Versal, the A72s use a GICv3 (Linux handles PL and AIE-related interrupts through it), while the R5Fs have a separate interrupt controller; on Ryzen AI the NPU appears to Linux as a PCI device and signals command completion to the `amdxdna` driver with message-signalled interrupts.

## Across the industry
| Controller | Where |
|---|---|
| NVIC | all Cortex-M |
| GICv2/v3/v4 | Cortex-A/R, Neoverse servers (v4 adds direct virtual interrupt injection) |
| APIC / x2APIC + MSI-X | x86 |
| PLIC / AIA | RISC-V |

## Gotchas
- Forgetting EOI on GIC leaves the interrupt active, blocking same/lower priorities.
- On Cortex-M, unhandled IRQs land in the default handler (often an infinite loop): looks like a hang.
- Level-triggered interrupts re-fire if the device's flag isn't cleared before return.

## Recall
- Q:: What does the Cortex-M vector table hold? ;; A:: The initial stack pointer and handler addresses for each exception and interrupt.
- Q:: Which GIC interrupt type handles shared peripherals? ;; A:: SPI (shared peripheral interrupt).
- Q:: What is an ITS in GICv3? ;; A:: The interrupt translation service that maps message-based interrupts (LPIs, e.g. MSI) to targets.
- Q:: Why keep ISRs short? ;; A:: They block lower-priority interrupts and add latency.
- Q:: What registers does Cortex-M stack automatically on exception entry? ;; A:: R0–R3, R12, LR, PC and xPSR.

## You can now…
- [ ] Describe the Cortex-M exception entry sequence and vector table
- [ ] Explain GIC distributor, redistributor, CPU interface and SGI/PPI/SPI/LPI
- [ ] State ISR design rules

## References
- Arm Cortex-M4 Technical Reference Manual: NVIC
- Arm GICv3 and GICv4 Software Overview
- Joseph Yiu, *The Definitive Guide to Arm Cortex-M3 and Cortex-M4 Processors*, exceptions chapter
