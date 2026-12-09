---
title: "Processes and threads"
tier: brief
crash: 4w
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Processes and threads

> **Prereqs:** [OS basics](01-os-basics.md) · **Home of:** processes and threads · **Used by:** [scheduling](03-scheduling.md), [IPC](09-ipc.md), [concurrency library](../06-cpp/10-concurrency-library.md)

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
Processes give isolation (one crash doesn't take down others); threads give cheap parallelism inside one address space. Choosing between them, and knowing what each costs, is a basic systems design decision.

## Mental model
```
process A: [address space: code | data | heap | mmap | stack T1 | stack T2]  + files, signals, PID
           threads T1, T2: own registers, stack, TLS; share everything else
process B: separate address space (talks to A only via IPC)
```
Linux implements both as `task_struct`s; threads are tasks that share an `mm` (memory descriptor).

## Core concepts
- **States**: new → ready ⇄ running → blocked (waiting for I/O/lock) → ready …; terminated → zombie until the parent `wait()`s.
- **Context switch**: save registers, switch kernel stack, (for processes) switch page-table base (CR3/TTBR); TLB flush is avoided with ASIDs/PCIDs. Indirect cost (cold caches) often exceeds the direct ~1–5 µs.
- **fork/exec/wait**:
```c
pid_t pid = fork();                 // child gets copy-on-write copy of the address space
if (pid == 0) { execvp("ls", argv); _exit(127); }   // replace image
int status; waitpid(pid, &status, 0);              // reap child, avoid zombie
```
  Copy-on-write: pages are shared read-only until one side writes, then copied. `posix_spawn`/`vfork` avoid the copy when exec follows immediately.
- **Threads**: `pthread_create` / `std::thread` → `clone()` with shared VM, files, signal handlers. 1:1 kernel threads on Linux; green threads/coroutines multiplex many user tasks on few kernel threads.
- **TLS**: `thread_local int x;` (C++), `__thread` (GCC); each thread gets its own copy (errno is thread-local).
- **Orphans** get re-parented to init (or a subreaper); **zombies** hold a PID until reaped.
- **Signals**: asynchronous notifications (SIGINT, SIGTERM, SIGCHLD, SIGSEGV); only async-signal-safe functions may be called in handlers.

## In my work
Compiler drivers spawn subprocesses (assemblers, linkers, the AIE compiler for each core), while host runtimes use threads (compile in parallel, wait on device completion). Python-based flows (IRON) use multiprocessing to get around the GIL for parallel compilation.

## Across the industry
| Model | Example |
|---|---|
| Process per worker | PostgreSQL, Chrome (site isolation), Python multiprocessing |
| Thread pool | most C++ servers, PyTorch intra-op threads |
| Async / coroutines | Go goroutines, Rust tokio, C++20 coroutines |

## Gotchas
- `fork()` in a multithreaded program copies only the calling thread; locks held by others stay locked in the child.
- Forgetting to reap children leaks zombies (and PIDs).
- Large processes forking (e.g. for a shell command) pay page-table copy costs even with COW.

## Recall
- Q:: Name process states. ;; A:: New, ready, running, blocked (waiting), terminated.
- Q:: What is a zombie process? ;; A:: A finished child whose parent hasn't called wait() yet.
- Q:: What does exec() do? ;; A:: Replaces the current process image with a new program.
- Q:: What do threads in a process share? ;; A:: Address space, heap, open files; each has its own stack and registers.
- Q:: What is TLS? ;; A:: Thread-local storage: per-thread instances of a variable.

## You can now…
- [ ] Draw the process state diagram and explain each transition
- [ ] Write fork/exec/wait correctly and explain copy-on-write
- [ ] Choose processes vs threads vs coroutines for a design

## References
- OSTEP chapters 4–5 and 26–27
- man fork(2), execve(2), wait(2), clone(2)
- Kerrisk, *The Linux Programming Interface*
