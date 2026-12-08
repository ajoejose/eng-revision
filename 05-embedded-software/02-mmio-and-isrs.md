---
title: "Register access and interrupt handlers"
tier: brief
crash: none
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Register access and interrupt handlers

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** register access patterns, HAL vs bare metal, ISR rules, shared data, critical sections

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
- Q:: Why use set/clear registers? ;; A:: They change bits atomically without read-modify-write.
- Q:: What happens if an ISR doesn't clear its flag? ;; A:: It re-fires immediately and can lock up the system.
- Q:: Where should heavy ISR work go? ;; A:: A deferred task or main loop.
- Q:: What is a HAL? ;; A:: A hardware abstraction layer of driver functions over registers.
- Q:: Typical MMIO access in C? ;; A:: *(volatile uint32_t *)ADDR = value;

## You can now…
- [ ] TODO

## References
TODO
