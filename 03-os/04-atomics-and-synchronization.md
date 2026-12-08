---
title: "Atomics and synchronisation"
tier: core
crash: 1w
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Atomics and synchronisation

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** race conditions, CAS and LL/SC, mutex, spinlock, semaphore, condition variable, RW lock, futex, producer–consumer, ABA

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
- Q:: What does CAS do? ;; A:: Atomically: if *addr == expected, write new and return success; otherwise fail and return the current value.
- Q:: Semaphore vs mutex? ;; A:: A semaphore counts resources and can be signalled by any thread; a mutex has an owner and allows one holder.
- Q:: What is a futex? ;; A:: A fast user-space mutex: atomic operations in user space, a syscall only to sleep or wake under contention.
- Q:: Classic producer–consumer solution? ;; A:: A bounded buffer with a mutex plus two condition variables (not full, not empty), or two semaphores.
- Q:: What is LL/SC? ;; A:: Load-linked/store-conditional: the store succeeds only if the location wasn't written since the load.

## You can now…
- [ ] TODO

## References
TODO
