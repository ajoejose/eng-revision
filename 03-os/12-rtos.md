---
title: "Real-time operating systems"
tier: brief
crash: none
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Real-time operating systems

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** determinism, tasks, queues, semaphores, tick vs tickless, FreeRTOS internals, RTOS vs general-purpose OS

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
- Q:: What does determinism mean for an RTOS? ;; A:: Worst-case timing is bounded and predictable.
- Q:: What is a tickless idle? ;; A:: Stopping the periodic tick while idle and waking only for the next scheduled event.
- Q:: Why give each task its own stack? ;; A:: Each task's context and local variables persist while it's not running.
- Q:: How should an ISR signal a task? ;; A:: Give a semaphore or send to a queue with the FromISR API, then yield if needed.
- Q:: Which scheduling policy do most RTOSes use? ;; A:: Pre-emptive fixed-priority.

## You can now…
- [ ] TODO

## References
TODO
