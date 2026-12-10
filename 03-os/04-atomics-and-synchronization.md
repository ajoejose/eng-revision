---
title: "Atomics and synchronisation"
tier: core
crash: 1w
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Atomics and synchronisation

> **Prereqs:** [processes and threads](02-processes-and-threads.md), [coherence and consistency](../02-computer-architecture/07-coherence-and-consistency.md) · **Home of:** synchronisation primitives (OS view) · **Used by:** [deadlocks](05-deadlocks.md), [C++ concurrency library](../06-cpp/11-concurrency-library.md), [RTOS](12-rtos.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- A **race condition** happens when the result depends on the timing of concurrent accesses; protect shared state with synchronisation.
- Hardware gives **atomic** read-modify-write: compare-and-swap (CAS, x86) or load-linked/store-conditional (LL/SC, ARM/RISC-V). Everything else is built on these.
- **Mutex**: sleep while waiting. **Spinlock**: busy-wait (only for very short sections, or where sleeping isn't allowed). **Semaphore**: a counter of available resources. **Condition variable**: wait for a condition under a mutex.
- Linux **futexes** make uncontended locks a user-space atomic, entering the kernel only on contention.
- Lock-free code avoids locks with CAS loops but must handle the **ABA problem** and memory ordering.

**Must-know numbers and formulas**
- Uncontended mutex ≈ 20 ns; contended → kernel, microseconds.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Mutex vs spinlock?* — A mutex puts the waiter to sleep (good for long waits); a spinlock busy-waits (good only for very short critical sections, or in interrupt context where sleeping isn't allowed).
2. *Why must condition variable waits be in a loop?* — Spurious wake-ups happen, and another thread may consume the condition first, so re-check the predicate after waking.
3. *What is the ABA problem?* — A CAS sees value A, another thread changes it to B and back to A, and the CAS wrongly succeeds; fix with tagged pointers or safe memory reclamation.

</details>
<!-- p0:end -->

---

## Why it exists

Threads sharing memory produce wrong results when their accesses interleave badly. Operating systems and runtimes provide primitives (mutexes, semaphores, condition variables) built on a few atomic hardware instructions. Knowing how they work and what they cost helps you pick the right one and avoid the classic bugs: races, deadlocks, lost wake-ups and priority inversion.

## Mental model

A single-occupancy bathroom with a key (mutex): one person at a time, others wait (sleep) or keep trying the door (spin). A semaphore is a car park with a counter of free spaces. A condition variable is a waiting room where people sleep until someone announces "the thing you're waiting for may have happened".

```
 counter++ in two threads without sync:
   T1: load c (5)           T2: load c (5)
   T1: add → 6              T2: add → 6
   T1: store 6              T2: store 6        → lost update (should be 7)
```

**Where the analogy breaks:** waiting threads can be woken spuriously, so they must always re-check the condition.

## Core concepts

### 1. Race conditions and critical sections
A race is when the outcome depends on timing. A critical section is code that must not run concurrently with others touching the same data.

### 2. Hardware atomics
Compare-and-swap (CAS: `lock cmpxchg` on x86), load-linked/store-conditional (LL/SC on Arm/RISC-V), atomic add/exchange. All locks and lock-free algorithms build on these, plus memory ordering ([coherence and consistency](../02-computer-architecture/07-coherence-and-consistency.md)).

### 3. Spinlocks and mutexes
A **spinlock** busy-waits on an atomic flag: lowest latency for very short sections, wastes CPU otherwise; used in kernels where sleeping isn't allowed (interrupt context). A **mutex** puts waiters to sleep. Linux **futexes** make uncontended locking a single user-space atomic operation and enter the kernel only to sleep or wake under contention. Real mutexes often spin briefly before sleeping.

### 4. Semaphores, condition variables, RW locks
- **Semaphore:** a counter; `wait` decrements (blocking at zero), `post` increments. Counting resources, or signalling from an ISR.
- **Condition variable:** wait for a predicate while atomically releasing a mutex; wake with notify. Always wait in a loop.
- **Reader-writer lock:** many readers or one writer.

### 5. Classic problems
Producer–consumer (bounded buffer), readers–writers, dining philosophers: each illustrates a failure mode (lost wake-ups, starvation, deadlock).

### 6. Lock-free and wait-free
Algorithms using CAS loops instead of locks: no thread can block others indefinitely, but they need careful memory ordering, ABA protection and memory reclamation.

### Running example: bounded queue between a host thread and a submission thread
```cpp
std::mutex m; std::condition_variable not_empty, not_full;
std::deque<Cmd> q; const size_t cap = 64;
void push(Cmd c) {
  std::unique_lock lk(m);
  not_full.wait(lk, [&] { return q.size() < cap; });   // predicate loop handles spurious wakes
  q.push_back(c);
  not_empty.notify_one();
}
Cmd pop() {
  std::unique_lock lk(m);
  not_empty.wait(lk, [&] { return !q.empty(); });
  Cmd c = q.front(); q.pop_front();
  not_full.notify_one();
  return c;
}
```

### 🔬 P2: Kernel-level synchronisation
RCU (read-copy-update), seqlocks, per-CPU data, `READ_ONCE`/`WRITE_ONCE` and memory barriers in Linux, MCS and queued spinlocks, and priority inheritance in PI futexes.

## In my work

Prompts:
- What synchronisation does a driver need between an interrupt handler and a thread waiting for an accelerator job?
- How do AIE locks compare with OS semaphores (hardware-backed counts, no sleeping)?

## Across the industry

| Primitive | Linux user space | Linux kernel | RTOS | Hardware accelerator |
|---|---|---|---|---|
| Mutual exclusion | pthread_mutex (futex) | mutex, spinlock | mutex with priority inheritance | locks (AIE), semaphores |
| Signalling | condvar, eventfd | completion, waitqueue | semaphore, event group | interrupts, fences |

## Gotchas

- **Waiting on a condition variable without a predicate loop.**
- **Spinlocks around long or blocking work.**
- **Locking order mismatches** (deadlock).
- **Assuming atomics alone publish other data** without proper ordering.

## Recall
- Q:: What does CAS do? ;; A:: Atomically: if *addr == expected, write new and return success; otherwise fail and return the current value.
- Q:: Semaphore vs mutex? ;; A:: A semaphore counts resources and can be signalled by any thread; a mutex has an owner and allows one holder.
- Q:: What is a futex? ;; A:: A fast user-space mutex: atomic operations in user space, a syscall only to sleep or wake under contention.
- Q:: Classic producer–consumer solution? ;; A:: A bounded buffer with a mutex plus two condition variables (not full, not empty), or two semaphores.
- Q:: What is LL/SC? ;; A:: Load-linked/store-conditional: the store succeeds only if the location wasn't written since the load.

## You can now…
- [ ] Explain races and critical sections with an example.
- [ ] Explain CAS and LL/SC and how locks use them.
- [ ] Choose between spinlock, mutex, semaphore, condition variable and RW lock.
- [ ] Write a correct bounded producer–consumer queue.

## References
- R. Arpaci-Dusseau, A. Arpaci-Dusseau, *Operating Systems: Three Easy Pieces*, concurrency chapters.
- U. Drepper, *Futexes Are Tricky*.
- M. Herlihy, N. Shavit, *The Art of Multiprocessor Programming*.
