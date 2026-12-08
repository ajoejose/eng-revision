---
title: "Deadlocks"
tier: brief
crash: 4w
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Deadlocks

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** Coffman conditions, prevention, avoidance, detection, priority inversion and inheritance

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
- Q:: What is a wait-for graph? ;; A:: A graph of which task waits for which; a cycle means deadlock.
- Q:: Deadlock vs livelock? ;; A:: Deadlock: tasks blocked forever. Livelock: tasks keep acting but make no progress.
- Q:: What does std::scoped_lock do with several mutexes? ;; A:: Locks them all using a deadlock-avoidance algorithm.
- Q:: What is the banker's algorithm? ;; A:: Grant a request only if the system stays in a safe state where all tasks can finish.
- Q:: Famous priority-inversion incident? ;; A:: Mars Pathfinder, 1997.

## You can now…
- [ ] TODO

## References
TODO
