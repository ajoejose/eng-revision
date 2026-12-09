---
title: "Deadlocks"
tier: brief
crash: 4w
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Deadlocks

> **Prereqs:** [atomics and synchronisation](04-atomics-and-synchronization.md) · **Home of:** deadlocks and priority inversion · **Used by:** [concurrency library](../06-cpp/10-concurrency-library.md), [runbook: NPU hang](../16-production-engineering/08-runbook-npu-hang.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- A **deadlock** is a cycle of tasks each waiting for a resource another holds.
- **Coffman conditions** (all four needed): mutual exclusion, hold and wait, no preemption, circular wait.
- Prevention: break a condition, most practically by **always acquiring locks in a global order**, or with `std::scoped_lock` / try-lock with back-off.
- Avoidance (banker's algorithm) and detection (wait-for graph) exist but are rare in practice.
- **Priority inversion**: a high-priority task waits on a lock held by a low one that a medium task pre-empts; fix with **priority inheritance** (the Mars Pathfinder bug).

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Four Coffman conditions?* — Mutual exclusion, hold and wait, no preemption, circular wait.
2. *Simplest practical deadlock prevention?* — A fixed global lock order, or acquire several locks at once with std::scoped_lock (deadlock-avoiding algorithm).
3. *Explain priority inversion and its fix.* — Low-priority L holds a lock, high H waits for it, medium M pre-empts L, so H waits on M. Priority inheritance raises L to H's priority while it holds the lock.

</details>
<!-- p0:end -->

---

<!-- brief page: keep the 2-minute box plus short, complete basics. Drop sections that don't apply. -->

## Why it exists
Deadlocks freeze systems with no error message. They come from simple, local decisions (lock A then B here, B then A there) that only fail under specific timing, so they're found in production. The same structure appears in dataflow hardware as hangs.

## Mental model
A **wait-for graph**: an edge T1 → T2 when T1 waits for something T2 holds. A cycle = deadlock.
```
T1 holds A, wants B ──▶ T2 holds B, wants A ──▶ T1      (cycle)
```

## Core concepts
- **Coffman conditions** (all four needed): mutual exclusion, hold and wait, no preemption, circular wait. Remove one and deadlock can't happen.
- **Prevention**:
  - **Lock ordering**: global order (by address, by level) → no circular wait. Lock-order checkers: Linux **lockdep**, TSan's deadlock detector.
  - **All at once**: `std::scoped_lock(a, b)` / `std::lock` (try-and-back-off algorithm).
  - **Try-lock with back-off**, timeouts (`try_lock_for`).
  - Avoid holding locks while calling unknown code (callbacks) or doing I/O.
- **Avoidance**: banker's algorithm (grant only if a safe completion order exists); rarely used outside textbooks.
- **Detection and recovery**: find cycles in the wait-for graph; kill or roll back a victim (databases do this).
- **Livelock**: tasks keep reacting to each other without progress (both back off and retry in sync); fix with randomised back-off.
- **Starvation**: a task never gets the resource (unfair locks, priority scheduling).
- **Priority inversion**: low-priority L holds a lock high-priority H needs; medium M preempts L; H waits on M indefinitely. Fixes: **priority inheritance** (L temporarily gets H's priority; `PTHREAD_PRIO_INHERIT`), **priority ceiling**. Mars Pathfinder (1997) resets were fixed by enabling inheritance in VxWorks.

## In my work
AIE designs deadlock the same way: core A holds a buffer (acquired lock) and waits for an output buffer that core B will only free after reading A's output, or a DMA waits for a buffer that a core never releases. Lock-acquire order and buffer counts (ObjectFIFO depth ≥ 2 for overlap) are the hardware version of lock ordering; see the [NPU hang runbook](../16-production-engineering/08-runbook-npu-hang.md).

## Across the industry
| Domain | Deadlock tool/practice |
|---|---|
| Linux kernel | lockdep validator |
| C++/Go | TSan, Go's runtime "all goroutines are asleep" detection |
| Databases | wait-for graph detection, victim abort |
| GPUs | `__syncthreads` in divergent code hangs; compute-sanitizer synccheck |
| Dataflow (AIE, FPGA) | buffer-depth analysis, simulation, traces |

## Gotchas
- Recursive locking of a non-recursive mutex self-deadlocks.
- Condition-variable waits without a predicate can miss notifications and hang.
- Lock ordering must include locks taken inside library calls.

## Recall
- Q:: What is a wait-for graph? ;; A:: A graph of which task waits for which; a cycle means deadlock.
- Q:: Deadlock vs livelock? ;; A:: Deadlock: tasks blocked forever. Livelock: tasks keep acting but make no progress.
- Q:: What does std::scoped_lock do with several mutexes? ;; A:: Locks them all using a deadlock-avoidance algorithm.
- Q:: What is the banker's algorithm? ;; A:: Grant a request only if the system stays in a safe state where all tasks can finish.
- Q:: Famous priority-inversion incident? ;; A:: Mars Pathfinder, 1997.

## You can now…
- [ ] State the four Coffman conditions and break each
- [ ] Fix a two-lock deadlock with ordering or scoped_lock
- [ ] Explain priority inversion and inheritance with the Pathfinder example

## References
- Coffman, Elphick and Shoshani, System Deadlocks (1971)
- OSTEP chapter 32
- Linux kernel documentation: lockdep design
- Glenn Reeves, What really happened on Mars (1997)
