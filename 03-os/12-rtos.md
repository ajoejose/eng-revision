---
title: "Real-time operating systems"
tier: brief
crash: none
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Real-time operating systems

> **Prereqs:** [scheduling](03-scheduling.md), [atomics and synchronisation](04-atomics-and-synchronization.md) · **Home of:** real-time operating systems · **Used by:** [MMIO and ISRs](../05-embedded-software/02-mmio-and-isrs.md), [embedded debugging](../09-debugging-profiling/06-embedded-debugging.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- A real-time OS guarantees **bounded response times** (determinism) rather than maximum throughput.
- Core objects: **tasks** with fixed priorities, **queues**, **semaphores/mutexes**, event groups, software timers.
- The scheduler is usually **pre-emptive fixed-priority** with optional time slicing; the highest-ready task always runs.
- Tick-based kernels wake every tick (e.g. 1 ms); **tickless** idle saves power by sleeping until the next event.
- FreeRTOS: tasks are TCBs + stacks; context switch via PendSV on Cortex-M; mutexes include priority inheritance.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *RTOS vs Linux?* — An RTOS gives predictable worst-case latency with a small footprint; Linux optimises average throughput and features (PREEMPT_RT narrows the gap).
2. *Mutex vs binary semaphore in FreeRTOS?* — A mutex has an owner and priority inheritance (for mutual exclusion); a binary semaphore has neither (for signalling, e.g. from an ISR).
3. *How does FreeRTOS switch tasks on Cortex-M?* — SysTick or an API call pends PendSV; the PendSV handler saves the current context to its stack and restores the next task's.

</details>
<!-- p0:end -->

---

<!-- brief page: keep the 2-minute box plus short, complete basics. Drop sections that don't apply. -->

## Why it exists
Motor control, audio, radios and safety systems need guaranteed worst-case response times, not good averages. An RTOS gives preemptive multitasking with bounded latencies in kilobytes of memory, where Linux would be too big and too unpredictable.

## Mental model
Highest-priority ready task always runs, immediately:
```
ISR (sensor data) → give semaphore → high-prio task becomes ready → preempts low-prio task at once
tasks: each has a TCB (priority, state, saved SP) + its own stack
```

## Core concepts
- **Determinism**: bounded interrupt latency and context-switch time; no unbounded operations in kernel paths.
- **Tasks**: create with a priority and stack size; states running, ready, blocked, suspended. Idle task runs when nothing else can (power saving hooks).
- **Scheduling**: preemptive fixed-priority; round robin among equal priorities (optional time slicing); priority assignment by rate-monotonic or deadline analysis.
- **Synchronisation and communication**: queues (copy data between tasks/ISRs), binary and counting semaphores (signalling), **mutexes with priority inheritance** (resource protection), event groups, task notifications (lightweight in FreeRTOS), stream/message buffers.
- **ISRs**: use `…FromISR` APIs, then `portYIELD_FROM_ISR(xHigherPriorityTaskWoken)` so the woken task runs right after the ISR.
- **Timing**: system tick (e.g. 1 kHz) drives delays and timeouts; **tickless idle** stops the tick while idle and sleeps until the next event, saving power.
- **FreeRTOS on Cortex-M**: context switch in the **PendSV** handler (lowest priority, so it runs after all ISRs), SysTick for the tick, SVC to start the first task; `configMAX_SYSCALL_INTERRUPT_PRIORITY` sets which ISRs may call RTOS APIs (BASEPRI masking).
- **Memory**: static allocation preferred for safety; heap schemes (heap_1…heap_5 in FreeRTOS); stack overflow detection hooks; MPU ports isolate tasks.
- **RTOS vs Linux**: µs-level determinism, small footprint vs rich drivers, MMU isolation, networking; PREEMPT_RT (merged in Linux 6.12) narrows the gap for soft/firm real-time.

## In my work
ESP32/STM32 FreeRTOS work used these primitives directly (sensor tasks, BLE/MQTT tasks, queues between ISRs and tasks). On Versal, the R5F cores can run FreeRTOS or bare-metal control code next to Linux on the A72s; the platform firmware itself is a small, deterministic task-based system.

## Across the industry
| RTOS | Notes |
|---|---|
| FreeRTOS | most widely used, MIT licence, AWS-maintained |
| Zephyr | Linux Foundation, device tree, broad driver support |
| ThreadX (Eclipse ThreadX) | safety certifications |
| VxWorks, QNX, INTEGRITY | commercial, safety-critical, aerospace/automotive |
| NuttX | POSIX-like, used in drones (PX4) |

## Gotchas
- Calling a blocking API from an ISR or with interrupts disabled deadlocks or asserts.
- Too-small task stacks cause random corruption; enable overflow checking.
- Priority inversion without inheritance (using binary semaphores as mutexes) causes missed deadlines.

## Recall
- Q:: What does determinism mean for an RTOS? ;; A:: Worst-case timing is bounded and predictable.
- Q:: What is a tickless idle? ;; A:: Stopping the periodic tick while idle and waking only for the next scheduled event.
- Q:: Why give each task its own stack? ;; A:: Each task's context and local variables persist while it's not running.
- Q:: How should an ISR signal a task? ;; A:: Give a semaphore or send to a queue with the FromISR API, then yield if needed.
- Q:: Which scheduling policy do most RTOSes use? ;; A:: Pre-emptive fixed-priority.

## You can now…
- [ ] Explain preemptive fixed-priority scheduling and tickless idle
- [ ] Signal a task from an ISR correctly with FromISR APIs and yield
- [ ] Explain how FreeRTOS switches context on Cortex-M

## References
- FreeRTOS kernel documentation and *Mastering the FreeRTOS Real Time Kernel*
- Zephyr Project documentation
- Liu and Layland (1973) for rate-monotonic analysis
