---
title: "Concurrency library"
tier: brief
crash: 1w
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Concurrency library

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** thread/jthread, mutex, condition_variable, latch/barrier/semaphore, future, std::execution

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
- Q:: What happens if a joinable std::thread is destroyed? ;; A:: std::terminate.
- Q:: Which guard locks multiple mutexes safely? ;; A:: std::scoped_lock.
- Q:: What is std::counting_semaphore? ;; A:: A C++20 semaphore with a counter.
- Q:: What does std::async return? ;; A:: A std::future for the result.
- Q:: What is a stop_token? ;; A:: A handle a jthread's function checks to see if stop was requested.

## You can now…
- [ ] TODO

## References
TODO
