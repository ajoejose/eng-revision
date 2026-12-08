---
title: "Scheduling"
tier: brief
crash: 4w
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Scheduling

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** FCFS, SJF, round robin, priorities, MLFQ, Linux CFS → EEVDF, real-time (RMS, EDF), affinity, NUMA

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- The scheduler picks which ready task runs next, balancing throughput, latency and fairness.
- Classic policies: FCFS, shortest job first, **round robin** (time slices), priorities, multilevel feedback queues.
- Linux used **CFS** (fair share by virtual runtime), replaced by **EEVDF** in 6.6, which adds latency-aware deadlines.
- Real-time scheduling: **rate-monotonic** (fixed priorities by period) and **EDF** (earliest deadline first); Linux offers SCHED_FIFO/RR/DEADLINE.
- For performance work, pin threads (**CPU affinity**) and respect **NUMA** to avoid migrations and remote memory.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Round robin trade-off?* — Short slices improve responsiveness but add context-switch overhead; long slices approach FCFS.
2. *What did CFS do?* — Gave each task CPU time proportional to its weight by always running the task with the lowest virtual runtime.
3. *Why pin threads in benchmarks?* — To avoid migrations that cool caches and to keep memory local on NUMA systems, reducing variance.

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
- Q:: What is starvation? ;; A:: A task never gets scheduled because others always take priority.
- Q:: What is EDF? ;; A:: Earliest-deadline-first: run the task with the nearest deadline.
- Q:: Which scheduler replaced CFS in Linux 6.6? ;; A:: EEVDF.
- Q:: Linux real-time policies? ;; A:: SCHED_FIFO, SCHED_RR, SCHED_DEADLINE.
- Q:: Tool to set CPU affinity? ;; A:: taskset (or sched_setaffinity, numactl).

## You can now…
- [ ] TODO

## References
TODO
