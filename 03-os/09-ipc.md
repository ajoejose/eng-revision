---
title: "Inter-process communication"
tier: brief
crash: none
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Inter-process communication

> **Prereqs:** [processes and threads](02-processes-and-threads.md) · **Home of:** inter-process communication · **Used by:** [file systems and I/O](08-file-systems-and-io.md), [LLM serving systems](../10-dl-fundamentals/10-llm-serving-systems.md)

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
Processes are isolated by design; IPC is how they cooperate. Serving systems (a Python front end talking to an inference engine), compiler drivers spawning tools, and runtimes sharing buffers with daemons all pick an IPC mechanism, and the choice decides copies, latency and failure behaviour.

## Mental model
```
copies through the kernel:  pipe / FIFO / socket / message queue     simple, ~µs, kernel buffers
no copies:                   shared memory (mmap)                     fastest, needs your own sync
notifications only:          signals, eventfd, futex                  wake-ups, no data
```

## Core concepts
- **Pipes**: `pipe(fd)` unidirectional byte stream between related processes (shell `|`); blocking when full/empty; **FIFOs** (`mkfifo`) for unrelated processes.
- **Sockets**: Unix domain (`AF_UNIX`, local, fast, can pass file descriptors with `SCM_RIGHTS` and credentials) or TCP/UDP (across machines). Stream vs datagram.
- **Message queues**: POSIX `mq_open` (message boundaries, priorities); System V queues (legacy).
- **Shared memory**: POSIX `shm_open` + `ftruncate` + `mmap(MAP_SHARED)`, or `memfd_create`; anonymous `MAP_SHARED` across `fork`. Synchronise with process-shared mutexes (`PTHREAD_PROCESS_SHARED`), semaphores, futexes or lock-free ring buffers.
- **Signals**: `kill`, `sigaction`; SIGKILL/SIGSTOP can't be caught; handlers must use only async-signal-safe functions (set a flag or write to a self-pipe/eventfd). `signalfd` turns signals into readable events.
- **eventfd / futex**: lightweight wake-ups; futex is the kernel primitive under pthread mutexes.
- **Higher level**: gRPC/protobuf, ZeroMQ, D-Bus, shared-memory transports (Plasma/Arrow, CUDA IPC handles for GPU memory between processes).
- **Choosing**: bulk data on one machine → shared memory; request/response → Unix sockets or RPC; streaming between tools → pipes; across machines → TCP/RDMA.

## In my work
Inference stacks often split into processes (a Python server, a native engine, a device daemon); passing large tensors through sockets costs copies, so they share buffers through shared memory or exported device buffer handles (dma-buf file descriptors passed over Unix sockets on Linux) and only send small control messages.

## Across the industry
| System | IPC |
|---|---|
| vLLM / SGLang | ZeroMQ / shared memory between API server and engine processes |
| PyTorch multiprocessing | shared memory tensors, CUDA IPC handles |
| Chrome | Mojo over platform channels + shared memory |
| Linux graphics/accelerators | dma-buf fds passed over Unix sockets |

## Gotchas
- Writing to a pipe whose reader exited raises SIGPIPE (kills the writer by default).
- Shared memory needs explicit cleanup (`shm_unlink`) or it outlives the processes.
- Non-async-signal-safe calls (malloc, printf) in signal handlers cause rare deadlocks.

## Recall
- Q:: What is a named pipe? ;; A:: A FIFO special file that unrelated processes can open.
- Q:: What signal does a segfault raise? ;; A:: SIGSEGV.
- Q:: How do you create POSIX shared memory? ;; A:: shm_open + ftruncate + mmap.
- Q:: What can Unix sockets pass besides data? ;; A:: File descriptors (SCM_RIGHTS).
- Q:: Which signal can't be caught? ;; A:: SIGKILL (and SIGSTOP).

## You can now…
- [ ] Choose an IPC mechanism from data size, latency and topology
- [ ] Set up POSIX shared memory with a process-shared lock
- [ ] Write signal handling safely with flags or signalfd

## References
- Kerrisk, *The Linux Programming Interface*, chapters 43–57
- man pipe(7), unix(7), shm_overview(7), signal(7)
- Linux kernel documentation: dma-buf sharing
