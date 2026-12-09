---
title: "Scheduling"
tier: brief
crash: 4w
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Scheduling

> **Prereqs:** [processes and threads](02-processes-and-threads.md) · **Home of:** CPU scheduling · **Used by:** [RTOS](12-rtos.md), [CPU parallelism](../12-parallel-programming/02-cpu-parallelism.md)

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
More runnable tasks than CPUs: something must choose who runs. The choice trades throughput, latency and fairness, and for real-time systems decides whether deadlines are met. For performance work, the scheduler is also a source of noise (migrations, preemption) you must control.

## Mental model
```
ready queue(s) ──pick──▶ CPU ──(slice ends / blocks / preempted)──▶ back to ready or wait queue
metrics: turnaround, response time, throughput, fairness, deadline misses
```

## Core concepts
| Policy | Idea | Trade-off |
|---|---|---|
| FCFS | run in arrival order | convoy effect |
| SJF / SRTF | shortest (remaining) job first | optimal average turnaround; needs length estimates; starvation |
| Round robin | fixed time slice, rotate | good response; overhead if slice too small |
| Priority | highest priority first | starvation → aging |
| MLFQ | multiple queues; demote CPU hogs, boost periodically | approximates SJF without knowing lengths |

- **Linux CFS** (2.6.23–6.5): tracks each task's virtual runtime (weighted by nice value) in a red-black tree; runs the task with the smallest vruntime.
- **EEVDF** (Linux 6.6+): each task gets a virtual deadline from its lag and requested slice; picks the eligible task with the earliest deadline, giving better latency control.
- **Real-time**: SCHED_FIFO (run until block/yield), SCHED_RR (FIFO with slices), SCHED_DEADLINE (EDF with runtime/period budgets).
  - **Rate-monotonic**: fixed priorities, shorter period → higher priority; schedulable if utilisation ≤ n(2^(1/n) − 1) (≈ 69% for large n).
  - **EDF**: dynamic priorities by deadline; schedulable up to 100% utilisation (single core, independent tasks).
- **Multicore**: per-CPU run queues, load balancing, **affinity** (`taskset`, `sched_setaffinity`), **isolcpus**/`nohz_full` to keep cores quiet, **NUMA** awareness (`numactl --cpunodebind --membind`).

## In my work
Benchmarking NPU inference from the host: pinning the submitting thread, avoiding migrations, and using a performance governor removes host-side jitter. On the device itself there's no OS scheduler: AIE cores run statically placed kernels, which is one reason their timing is predictable.

## Across the industry
| System | Scheduler |
|---|---|
| Linux desktop/server | EEVDF (6.6+), sched_ext for BPF-defined policies (6.12+) |
| FreeRTOS, Zephyr | fixed-priority preemptive (+ round robin at equal priority) |
| GPUs | hardware warp schedulers; driver/firmware time-slicing between contexts |
| Kubernetes | cluster-level scheduling (bin packing), different layer |

## Gotchas
- Priority inversion: see [deadlocks](05-deadlocks.md).
- RT tasks at 100% CPU can starve the system; Linux throttles RT by default (95%).
- Benchmarks without pinning show bimodal results from migrations.

## Recall
- Q:: What is starvation? ;; A:: A task never gets scheduled because others always take priority.
- Q:: What is EDF? ;; A:: Earliest-deadline-first: run the task with the nearest deadline.
- Q:: Which scheduler replaced CFS in Linux 6.6? ;; A:: EEVDF.
- Q:: Linux real-time policies? ;; A:: SCHED_FIFO, SCHED_RR, SCHED_DEADLINE.
- Q:: Tool to set CPU affinity? ;; A:: taskset (or sched_setaffinity, numactl).

## You can now…
- [ ] Compare FCFS, SJF, RR, priority and MLFQ
- [ ] Explain CFS vs EEVDF and Linux RT policies
- [ ] Apply the rate-monotonic bound and EDF schedulability test

## References
- OSTEP chapters 7–10
- Linux kernel documentation: EEVDF and sched-deadline
- Liu and Layland, Scheduling Algorithms for Multiprogramming in a Hard-Real-Time Environment (1973)
