---
title: "OS basics"
tier: brief
crash: 4w
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# OS basics

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** kernel vs user mode, system calls, interrupts vs exceptions vs traps, kernel designs

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- The OS kernel runs in **privileged (kernel) mode**; applications run in **user mode** and can't touch hardware or other processes' memory directly.
- Applications ask the kernel for services with **system calls** (read, write, mmap, ioctl), which switch modes via a trap instruction (`syscall` on x86-64, `svc` on ARM).
- **Interrupts** come from devices asynchronously; **exceptions** come from the current instruction (page fault, divide by zero); **traps** are deliberate (syscalls).
- Kernel designs: **monolithic** (Linux: drivers in the kernel, fast), **microkernel** (services in user space, isolated), **hybrid**.
- A system call costs roughly 100 ns to a few µs, so batch work and avoid syscalls in hot loops.

**Must-know numbers and formulas**
- Syscall overhead ≈ 0.1–1 µs; context switch ≈ 1–5 µs.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *What happens during a system call?* — User code puts arguments in registers and executes the trap instruction; the CPU switches to kernel mode and jumps to the syscall handler, which validates arguments, does the work and returns to user mode.
2. *Interrupt vs exception?* — An interrupt is asynchronous and comes from a device; an exception is synchronous and caused by the instruction being executed.
3. *Monolithic vs microkernel?* — Monolithic runs drivers and services in kernel space (fast, a bug can crash everything); microkernel runs them as user processes communicating by messages (isolated, more overhead).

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
- Q:: Why does user mode exist? ;; A:: To protect the system: user code can't run privileged instructions or access other processes' memory.
- Q:: Which instruction enters the kernel on x86-64? ;; A:: syscall.
- Q:: Is a page fault an interrupt or an exception? ;; A:: An exception (synchronous, caused by an instruction).
- Q:: What kind of kernel is Linux? ;; A:: Monolithic with loadable modules.
- Q:: How do you reduce syscall overhead? ;; A:: Batch work per call, use mmap or io_uring, avoid syscalls in hot loops.

## You can now…
- [ ] TODO

## References
TODO
