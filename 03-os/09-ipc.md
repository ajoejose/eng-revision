---
title: "Inter-process communication"
tier: brief
crash: none
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Inter-process communication

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** pipes, shared memory, message queues, sockets, signals

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Processes communicate through **pipes** (byte streams, parent–child), **FIFOs** (named pipes), **message queues**, **sockets** (local or network) and **shared memory**.
- **Shared memory** is fastest (no copies) but needs its own synchronisation (semaphores, futexes, atomics).
- **Signals** are asynchronous notifications (SIGINT, SIGSEGV); handlers may only call async-signal-safe functions.
- Unix domain sockets can also pass file descriptors between processes.
- Choose by need: throughput → shared memory; simplicity → pipes/sockets; across machines → sockets/RPC.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Fastest IPC and its catch?* — Shared memory: no copying, but you must synchronise access yourself.
2. *Why can't you call printf in a signal handler?* — It isn't async-signal-safe: it may hold locks the interrupted code also holds, causing deadlock.
3. *Pipe vs socket?* — Pipes are one-way byte streams between related processes; sockets are bidirectional and can connect unrelated processes or machines.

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
- Q:: What is a named pipe? ;; A:: A FIFO special file that unrelated processes can open.
- Q:: What signal does a segfault raise? ;; A:: SIGSEGV.
- Q:: How do you create POSIX shared memory? ;; A:: shm_open + ftruncate + mmap.
- Q:: What can Unix sockets pass besides data? ;; A:: File descriptors (SCM_RIGHTS).
- Q:: Which signal can't be caught? ;; A:: SIGKILL (and SIGSTOP).

## You can now…
- [ ] TODO

## References
TODO
