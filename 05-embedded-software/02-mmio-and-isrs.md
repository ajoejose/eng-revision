---
title: "Register access and interrupt handlers"
tier: brief
crash: none
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Register access and interrupt handlers

> **Prereqs:** [C for embedded](01-c-for-embedded.md), [interrupt controllers](../04-embedded-architecture/04-interrupt-controllers.md) · **Home of:** register access and interrupt handlers · **Used by:** [peripherals and protocols](04-peripherals-and-protocols.md), [RTOS](../03-os/12-rtos.md), [device drivers](../03-os/11-device-drivers.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Access registers through `volatile` pointers to fixed addresses, using read-modify-write with masks; vendor HALs wrap this.
- Prefer atomic set/clear registers when the hardware provides them, to avoid races in read-modify-write.
- ISR rules: short, no blocking, no heavy library calls, clear the interrupt flag, defer work to a task.
- Data shared with an ISR must be `volatile` (or atomic) and protected by briefly disabling interrupts or using lock-free techniques.
- Bare metal vs HAL: HALs are portable and quick to start; bare-metal register code is smaller and more predictable.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Why can read-modify-write of a register be unsafe?* — An interrupt between read and write may change the register, and your write then undoes its change.
2. *What must every ISR do?* — Clear or acknowledge the interrupt source and finish quickly.
3. *How do you protect data shared with an ISR?* — Make it volatile/atomic and use a short critical section (disable interrupts) or a lock-free single-producer/single-consumer buffer.

</details>
<!-- p0:end -->

---

<!-- brief page: keep the 2-minute box plus short, complete basics. Drop sections that don't apply. -->

## Why it exists
Drivers and firmware control hardware by reading and writing registers, and react to it through interrupts. Most embedded bugs come from these two places: races on shared registers and data, and interrupt handlers that do too much.

## Mental model
```
main/task context  ──shared data (volatile/atomic, protected)──  ISR context
       │ read-modify-write registers                                 │ clear flag, capture data, signal task
       ▼                                                             ▼
                    peripheral registers (MMIO)
```

## Core concepts
- **Register access**:
```c
typedef struct { volatile uint32_t CR, SR, DR, BRR; } UART_TypeDef;   // CMSIS-style layout
#define UART1 ((UART_TypeDef *)0x40011000u)
UART1->CR |= UART_CR_TXEIE;                 // read-modify-write: set one bit
while (!(UART1->SR & UART_SR_TXE)) {}        // poll status
UART1->DR = byte;
```
- **Read-modify-write races**: if an ISR modifies the same register between your read and write, its change is lost. Fixes: atomic **set/clear/toggle registers** (e.g. GPIO BSRR), bit-banding (Cortex-M3/M4), or disable interrupts around the update.
- **Write-to-clear / read-to-clear** flags: know which; reading a status register can clear it.
- **Barriers**: after configuring a peripheral or clearing an interrupt flag, a `__DSB()` may be needed so the write completes before returning from the ISR (otherwise the IRQ can re-fire).
- **ISR rules**: short and bounded; clear the source; no blocking calls, no `printf`, no `malloc`; copy data to a buffer and signal a task (semaphore/queue `…FromISR`) or set a flag.
- **Shared data**: `volatile` for visibility, atomic types or critical sections for consistency (multi-word data, counters). Critical section: `__disable_irq()` … `__enable_irq()` (or save/restore PRIMASK; BASEPRI to mask only lower priorities).
- **Ring buffers** (single producer ISR, single consumer task) work lock-free with careful index updates.
- **HAL vs bare metal**: vendor HALs (STM32 HAL/LL, nRF SDK) speed up bring-up; LL/bare-metal register code is smaller and more predictable; Zephyr/Linux provide driver models.

## In my work
Host-side NPU code talks to firmware through mailboxes and command queues rather than raw registers, but the patterns are the same: doorbell writes after memory barriers, completion interrupts that only record status and wake a waiting thread, and careful ownership of shared command buffers.

## Across the industry
| Environment | Register access |
|---|---|
| Bare-metal MCU | CMSIS device headers, LL drivers |
| Zephyr / FreeRTOS | device-tree driven drivers, HALs |
| Linux kernel | `readl`/`writel` (with barriers), `ioremap`, regmap |
| FPGA PL from Arm | AXI4-Lite registers via UIO/`mmap` or kernel drivers |

## Gotchas
- Optimiser removes polling loops on non-volatile registers.
- Long critical sections increase interrupt latency for everything.
- Clearing a flag at the very end of an ISR without a barrier can cause a spurious second entry.

## Recall
- Q:: Why use set/clear registers? ;; A:: They change bits atomically without read-modify-write.
- Q:: What happens if an ISR doesn't clear its flag? ;; A:: It re-fires immediately and can lock up the system.
- Q:: Where should heavy ISR work go? ;; A:: A deferred task or main loop.
- Q:: What is a HAL? ;; A:: A hardware abstraction layer of driver functions over registers.
- Q:: Typical MMIO access in C? ;; A:: *(volatile uint32_t *)ADDR = value;

## You can now…
- [ ] Write safe register read-modify-write code and use set/clear registers
- [ ] Write an ISR that defers work and protects shared data
- [ ] Build a lock-free single-producer single-consumer ring buffer

## References
- Arm CMSIS-Core documentation
- Joseph Yiu, *The Definitive Guide to Arm Cortex-M3 and Cortex-M4 Processors*
- Linux kernel documentation: memory barriers and MMIO accessors
