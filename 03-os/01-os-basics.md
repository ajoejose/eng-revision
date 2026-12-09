---
title: "OS basics"
tier: brief
crash: 4w
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# OS basics

> **Prereqs:** [ISA](../02-computer-architecture/01-isa.md) · **Home of:** OS fundamentals · **Used by:** every OS page, [device drivers](11-device-drivers.md)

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
Programs share one machine; the OS makes that safe and fair. It isolates processes, multiplexes CPUs and memory, and wraps hardware in a stable interface. Every performance question that crosses into the kernel (I/O, memory mapping, launching work on an accelerator) starts here.

## Mental model
```
user mode:    app ── libc ──┐                      ring 3 / EL0
                            │ syscall (trap)
kernel mode:  syscall table → subsystems (sched, mm, vfs, net, drivers)   ring 0 / EL1
                            │
hardware:     CPU, MMU, timers, devices ── interrupts ──▶ kernel handlers
```
The kernel is entered three ways: system calls (deliberate), exceptions (caused by the current instruction), interrupts (from devices, asynchronous).

## Core concepts
- **Privilege levels**: x86 rings 0/3; Arm exception levels EL0 (user), EL1 (kernel), EL2 (hypervisor), EL3 (secure monitor). Privileged instructions (page-table base, interrupt masking, I/O) fault in user mode.
- **System calls**: libc wrapper puts the syscall number and args in registers, executes `syscall` (x86-64) or `svc #0` (AArch64); the kernel validates args, does the work, returns. `vDSO` makes some calls (`clock_gettime`) run in user space without a mode switch.
- **Exceptions**: page fault (handled transparently or SIGSEGV), divide by zero (SIGFPE), illegal instruction (SIGILL), breakpoint (debugger).
- **Interrupts**: device signals via the interrupt controller (APIC, GIC); top half (fast, in interrupt context) + bottom half (softirq, tasklet, workqueue, threaded IRQ).
- **Kernel designs**: monolithic (Linux, BSD: drivers in kernel, fast calls), microkernel (seL4, QNX: drivers as user processes, isolation, IPC cost), hybrid (Windows NT, XNU).
- **Costs**: syscall ~0.1–1 µs (more with mitigations), context switch ~1–5 µs plus cache/TLB effects; **io_uring** batches I/O through shared rings to cut syscalls.

## In my work
Driving an NPU crosses this boundary constantly: XRT calls into the `amdxdna` kernel driver with `ioctl`s to create contexts, allocate and map buffers (`mmap`), and submit commands; completions come back as interrupts. Keeping submissions batched and buffers pre-mapped avoids paying syscall and mapping costs per inference.

## Across the industry
| OS | Kernel type | Accelerator interface |
|---|---|---|
| Linux | monolithic + modules | DRM/accel subsystem drivers (`amdxdna`, `habanalabs`, `ivpu`), ioctls |
| Windows | hybrid | WDDM/MCDM drivers for GPUs and NPUs |
| QNX, seL4 | microkernel | user-space drivers |

## Gotchas
- A syscall in a hot loop (e.g. `clock_gettime` without vDSO, small `read`s) can dominate runtime.
- Interrupt handlers must not sleep; long work goes to bottom halves.
- "Kernel" is ambiguous: OS kernel vs compute kernel.

## Recall
- Q:: Why does user mode exist? ;; A:: To protect the system: user code can't run privileged instructions or access other processes' memory.
- Q:: Which instruction enters the kernel on x86-64? ;; A:: syscall.
- Q:: Is a page fault an interrupt or an exception? ;; A:: An exception (synchronous, caused by an instruction).
- Q:: What kind of kernel is Linux? ;; A:: Monolithic with loadable modules.
- Q:: How do you reduce syscall overhead? ;; A:: Batch work per call, use mmap or io_uring, avoid syscalls in hot loops.

## You can now…
- [ ] Explain user vs kernel mode and how a syscall enters the kernel
- [ ] Distinguish interrupts, exceptions and traps with examples
- [ ] Compare monolithic and microkernel designs

## References
- Arpaci-Dusseau, *Operating Systems: Three Easy Pieces* (OSTEP), chapters 4–6
- Linux kernel documentation: accel subsystem
- Love, *Linux Kernel Development*
