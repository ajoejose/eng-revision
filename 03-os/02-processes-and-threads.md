---
title: "Processes and threads"
tier: brief
crash: 4w
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Processes and threads

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** PCB, states, context switch cost, fork/exec/wait, copy-on-write, kernel vs user threads, TLS

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- A **process** has its own address space and resources; **threads** in a process share memory but have their own stack and registers.
- The kernel tracks each in a control block (PCB/task_struct); states: new, ready, running, blocked, terminated.
- A **context switch** saves one task's registers and loads another's; switching processes also changes the address space (TLB effects).
- `fork()` copies a process using **copy-on-write**; `exec()` replaces its program; `wait()` collects the child's exit status.
- Thread-local storage (TLS) gives each thread its own copy of a variable.

**Must-know numbers and formulas**
- Context switch ≈ 1–5 µs direct cost, plus cache and TLB refill.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Process vs thread?* — Processes have separate address spaces (isolation, costly communication); threads share one (cheap communication, need synchronisation).
2. *What is copy-on-write in fork?* — Parent and child share pages marked read-only; a page is copied only when one of them writes to it.
3. *Why are context switches expensive?* — Saving and restoring state, kernel entry, and especially cold caches and TLB after the switch.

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
- Q:: Name process states. ;; A:: New, ready, running, blocked (waiting), terminated.
- Q:: What is a zombie process? ;; A:: A finished child whose parent hasn't called wait() yet.
- Q:: What does exec() do? ;; A:: Replaces the current process image with a new program.
- Q:: What do threads in a process share? ;; A:: Address space, heap, open files; each has its own stack and registers.
- Q:: What is TLS? ;; A:: Thread-local storage: per-thread instances of a variable.

## You can now…
- [ ] TODO

## References
TODO
