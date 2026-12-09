---
title: "Concurrency library"
tier: brief
crash: 1w
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Concurrency library

> **Prereqs:** [memory model and atomics](09-memory-model-and-atomics.md), [classes and RAII](03-classes-and-raii.md) · **Home of:** C++ threads, locks and sync primitives · **Used by:** [CPU parallelism](../12-parallel-programming/02-cpu-parallelism.md), [deadlocks](../03-os/05-deadlocks.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- `std::thread` runs a function; `std::jthread` (C++20) joins automatically and supports cooperative cancellation via `stop_token`.
- Locks: `std::mutex` with RAII guards `lock_guard`, `unique_lock`, `scoped_lock` (several mutexes without deadlock); `shared_mutex` for readers/writers.
- `condition_variable` waits for a predicate; C++20 adds `latch`, `barrier`, `counting_semaphore` and `atomic::wait/notify`.
- `std::async` and `future`/`promise` move results between threads.
- C++26 `std::execution` (senders/receivers) provides a composable async model; for performance, use thread pools rather than a thread per task.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *thread vs jthread?* — jthread joins in its destructor (no std::terminate if you forget) and supports stop_token cancellation.
2. *latch vs barrier?* — A latch is single-use: threads count down to zero. A barrier is reusable across phases and can run a completion step each phase.
3. *Why use a thread pool?* — Creating threads costs microseconds and many threads oversubscribe cores; a pool reuses a fixed set of workers.

</details>
<!-- p0:end -->

---

<!-- brief page: keep the 2-minute box plus short, complete basics. Drop sections that don't apply. -->

## Why it exists
Before C++11 every platform had its own thread API (pthreads, Win32). The standard library gives portable threads, locks and synchronisation built on the C++ memory model, with RAII to make unlocking automatic.

## Mental model
Three layers, from low to high:
```
atomics (lock-free, memory_order)          → page 09
mutexes + condition_variable, latch/barrier → shared state with blocking
futures, async, std::execution              → pass results, compose async work
```
Pick the highest layer that is fast enough.

## Core concepts
**Threads.** `std::thread t(f, args...)` must be `join()`ed or `detach()`ed before destruction, or `std::terminate` runs. `std::jthread` (C++20) joins in its destructor and passes a `std::stop_token` the function can poll.

**Locks.**
```cpp
std::mutex m;
{ std::lock_guard g(m); ++counter; }          // simplest
std::unique_lock u(m);                         // movable, unlockable, needed by condition_variable
std::scoped_lock s(m1, m2);                    // locks several without deadlock (C++17)
std::shared_mutex rw; std::shared_lock r(rw);  // many readers, one writer
```

**Waiting for a condition.**
```cpp
std::condition_variable cv; bool ready = false;
// waiter
std::unique_lock lk(m); cv.wait(lk, [&]{ return ready; });   // predicate handles spurious wakeups
// notifier
{ std::lock_guard g(m); ready = true; } cv.notify_one();
```

**C++20 primitives.** `std::latch` (count down once, then everyone proceeds), `std::barrier` (reusable per phase, optional completion function), `std::counting_semaphore` (limit concurrent access), `atomic<T>::wait/notify` (futex-like blocking on an atomic).

**Results across threads.** `std::promise` sets a value; its `std::future` gets it (blocking). `std::async(std::launch::async, f)` runs f on a new thread and returns a future; the future's destructor blocks until done.

**C++26 `std::execution`.** Senders describe work, schedulers say where it runs, and algorithms (`then`, `when_all`, `let_value`) compose them without blocking threads.

## In my work
Host-side runtimes (compiling kernels in parallel, submitting work to the NPU via XRT, waiting on completion) use exactly these pieces: a thread pool for compilation, a condition variable or future to wait for device completion, and a mutex around shared caches of compiled kernels.

## Across the industry
| Need | C++ standard | Elsewhere |
|---|---|---|
| Parallel loops | `std::for_each(std::execution::par, …)` | OpenMP, TBB |
| Task graphs | `std::execution` (C++26) | TBB flow graph, Taskflow |
| GPU streams | none | CUDA streams and events |

## Gotchas
- Always wait on a condition variable with a predicate; spurious wakeups happen.
- Notify after changing the shared state under the lock, or the waiter can miss it.
- `std::async` with the default policy may run lazily on the calling thread.
- Lock ordering prevents deadlock; `scoped_lock` handles it for you.
- A thread per small task is slow; use a pool.

## Recall
- Q:: What happens if a joinable std::thread is destroyed? ;; A:: std::terminate.
- Q:: Which guard locks multiple mutexes safely? ;; A:: std::scoped_lock.
- Q:: What is std::counting_semaphore? ;; A:: A C++20 semaphore with a counter.
- Q:: What does std::async return? ;; A:: A std::future for the result.
- Q:: What is a stop_token? ;; A:: A handle a jthread's function checks to see if stop was requested.

## You can now…
- [ ] Write a producer–consumer queue with mutex and condition_variable
- [ ] Choose between latch, barrier, semaphore and future for a given sync problem
- [ ] Explain jthread's stop_token cancellation

## References
- cppreference: Thread support library
- Anthony Williams, *C++ Concurrency in Action* (2nd ed.)
- P2300 std::execution
