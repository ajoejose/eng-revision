//! ---
//! title: "Concurrency library"
//! tier: brief
//! crash: 1w
//! roles: [all]
//! status: draft         # stub → p0 → draft → reviewed
//! recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
//! last_tested: null
//! last_verified: null   # for industry facts
//! ---

//@ hide
// This file is the page AND the lab: tools/literate.py turns the //! lines into
// 11-concurrency-library.md, and CMake (labs/cpp) builds and runs it as a test.
//   g++ -std=c++23 -O2 -pthread 06-cpp/11-concurrency-library.cpp -latomic && ./a.out
#include <atomic>
#include <barrier>
#include <chrono>
#include <condition_variable>
#include <deque>
#include <functional>
#include <future>
#include <latch>
#include <mutex>
#include <numeric>
#include <optional>
#include <semaphore>
#include <shared_mutex>
#include <stdexcept>
#include <string>
#include <thread>
#include <vector>

#include "../labs/cpp/lab.hpp"

using namespace std::chrono_literals;
//@ show

//!
//! # Concurrency library
//!
//! > **Prereqs:** [memory model and atomics](10-memory-model-and-atomics.md), [processes and threads](../03-os/02-processes-and-threads.md), [deadlocks](../03-os/05-deadlocks.md) · **Home of:** `std::thread`/`jthread` and stop tokens, mutexes and lock types, condition variables, a blocking queue and a thread pool, futures/promises/`async`, latch/barrier/semaphore, `std::execution` · **Used by:** [CPU parallelism](../12-parallel-programming/02-cpu-parallelism.md), [systems coding bank](../18-interview/04-systems-coding-bank.md)
//!
//! ## ⚡ 2-minute version
//! <!-- p0:start -->
//! **TL;DR**
//! - `std::thread` must be `join()`ed or `detach()`ed before it's destroyed, or `std::terminate` runs. **`std::jthread`** (C++20) joins in its destructor and passes a **`std::stop_token`** for cooperative cancellation. Arguments are **copied** into the thread; use `std::ref` to pass references.
//! - Locks are RAII: `lock_guard` (simplest), `unique_lock` (movable, unlockable, needed by condition variables), **`scoped_lock`** (locks several mutexes without deadlock), `shared_lock` + `shared_mutex` (many readers or one writer).
//! - A **condition variable** waits for a *condition on shared state*, not for a signal: always `cv.wait(lock, predicate)`, which handles spurious wakeups and lost notifications. Change the state under the mutex, then notify.
//! - **Futures:** `promise` → `future` carries one value or exception between threads; `packaged_task` wraps a callable; `std::async(std::launch::async, f)` runs f on a new thread, and **its future's destructor blocks** until f finishes.
//! - C++20 adds **`latch`** (one-shot countdown), **`barrier`** (reusable phase sync with a completion step), **`counting_semaphore`** (limit concurrency) and `atomic::wait/notify`. C++26 adds **`std::execution`** (senders/receivers) for composing asynchronous work.
//!
//! <details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>
//!
//! 1. *Write a thread-safe bounded blocking queue.* — A `deque` + one mutex + two condition variables (`not_empty`, `not_full`) + a `closed` flag. `push` waits on `not_full` with predicate `size < cap || closed`; `pop` waits on `not_empty` with `!empty || closed`; each notifies the other side after unlocking. `close()` sets the flag under the lock and `notify_all`s both. (Code below.)
//! 2. *Why must you use a predicate with condition_variable::wait?* — Waits can wake spuriously, and a notification sent before the waiter started waiting is lost. Checking the shared condition under the mutex, in a loop, handles both; `wait(lock, pred)` is that loop.
//! 3. *How do you avoid deadlock with two mutexes?* — Lock them in one global order everywhere, or acquire both at once with `std::scoped_lock(m1, m2)` (deadlock-avoidance algorithm). Also: don't call unknown code (callbacks) while holding a lock, and keep critical sections short.
//!
//! </details>
//! <!-- p0:end -->
//!
//! ---
//!
//! ## Why it exists
//!
//! Atomics and the memory model are the foundation, but almost all concurrent code should be built from higher-level pieces: threads with clear lifetimes, mutexes that protect invariants, condition variables to wait for state changes, queues and pools to hand work between threads, and futures to return results. The standard library has grown these step by step (threads and mutexes in C++11, shared mutexes in C++14/17, `jthread`, latches, barriers and semaphores in C++20, senders/receivers in C++26). Interviews for runtime and systems roles regularly ask you to write a blocking queue or thread pool from scratch.
//!
//! ## Mental model
//!
//! ```
//!  producers ──push──► [ mutex | deque | not_full cv | not_empty cv | closed ] ──pop──► consumers
//!                          ▲ every access to the shared state happens with the mutex held
//!                          ▲ waiters sleep on a cv until the *state* they need is true
//!  futures:   thread A ── promise.set_value(x) ──────────────► future.get() in thread B (blocks until ready)
//! ```
//!
//! A mutex protects an **invariant** over some data (the deque and its size), not a piece of code. A condition variable is a waiting room attached to a mutex: you go in when the state isn't what you need, and someone who changes the state wakes you to re-check.
//!
//! ## Core concepts
//!
//! ### 1. Threads
//!

int thread_basics() {
  std::vector<int> results(1);
  auto work = [](std::vector<int>& out, int x) { out[0] = x; };
  std::thread t(work, std::ref(results), 42);   // args are decay-copied; std::ref passes a reference
  t.join();                                     // or t.detach(): rarely right

  std::atomic<int> polls{0};
  {
    std::jthread w([&polls](std::stop_token st) {   // C++20
      while (!st.stop_requested()) { ++polls; std::this_thread::yield(); }   // poll_device()
    });
  }                                             // ~jthread: request_stop() then join()
  return results[0];
}

//!
//! - Destroying a joinable `std::thread` calls `std::terminate`. That includes an exception unwinding past it, which is why `jthread` (or a joining RAII wrapper) is the default.
//! - **Cooperative cancellation:** a `std::stop_source` issues requests, a `std::stop_token` observes them, and `std::stop_callback` runs a function when a stop is requested (e.g. to wake a blocking call). `std::condition_variable_any::wait(lock, stoken, pred)` returns early on a stop request.
//! - `std::thread::hardware_concurrency()` is a hint (may be 0). `std::this_thread::sleep_for`, `yield`, `get_id`.
//! - `detach` leaves the thread running with nobody owning it; it must not touch anything that can be destroyed, including globals at program exit.
//!
//! ### 2. Mutexes and locks
//!
//! | Mutex | For |
//! |---|---|
//! | `std::mutex` | the default |
//! | `std::recursive_mutex` | the same thread may lock again (usually a design smell) |
//! | `std::timed_mutex` | `try_lock_for` / `try_lock_until` |
//! | `std::shared_mutex` (C++17) | many concurrent readers *or* one writer |
//!
//! | Lock | Properties |
//! |---|---|
//! | `std::lock_guard` | lock in constructor, unlock in destructor; nothing else |
//! | `std::unique_lock` | movable, can `unlock()`/`lock()` again, deferred/try/timed locking; needed by `condition_variable` |
//! | `std::scoped_lock` (C++17) | locks any number of mutexes at once with deadlock avoidance |
//! | `std::shared_lock` | shared (reader) ownership of a `shared_mutex` |
//!

struct Account { std::mutex m; long balance; };
void transfer(Account& from, Account& to, long amount) {
  std::scoped_lock lk(from.m, to.m);   // safe even when another thread calls transfer(to, from)
  from.balance -= amount;
  to.balance += amount;
}

//!
//! **Deadlock** needs four conditions (mutual exclusion, hold and wait, no preemption, circular wait, [deadlocks](../03-os/05-deadlocks.md)); you break circular wait with a global lock order or `scoped_lock`. Other rules: keep critical sections short; never call user callbacks, `notify` handlers or blocking I/O while holding a lock; protect *invariants*, so related fields share one mutex. `shared_mutex` helps only when reads are long and frequent; its bookkeeping makes short read sections slower than a plain mutex.
//!
//! ### 3. Condition variables
//!

bool cv_handoff() {
  std::mutex m; std::condition_variable cv; bool ready = false;
  std::jthread notifier([&] {
    { std::lock_guard g(m); ready = true; }  // change the state under the mutex...
    cv.notify_one();                         // ...then notify (unlocked is fine and avoids a wake-then-block)
  });
  std::unique_lock lk(m);                    // the waiter
  cv.wait(lk, [&] { return ready; });        // = while (!ready) cv.wait(lk);
  return ready;
}

//!
//! - `wait` atomically unlocks the mutex and sleeps; it re-locks before returning.
//! - **Spurious wakeups** happen; **lost wakeups** happen if you notify before the waiter waits. The predicate, checked under the mutex, handles both.
//! - Changing `ready` without holding the mutex (even if it's atomic) can lose a wakeup: the waiter checks the predicate, you set and notify, then the waiter sleeps forever.
//! - `notify_one` wakes one waiter, `notify_all` wakes all (use it for state changes everyone cares about, like shutdown).
//!
//! ### 4. A bounded blocking queue
//!

template <class T>
class BlockingQueue {
 public:
  explicit BlockingQueue(std::size_t cap) : cap_(cap) {}
  bool push(T v) {                                   // blocks while full; false if closed
    std::unique_lock lk(m_);
    not_full_.wait(lk, [&] { return q_.size() < cap_ || closed_; });
    if (closed_) return false;
    q_.push_back(std::move(v));
    lk.unlock();                                     // notify without holding the lock
    not_empty_.notify_one();
    return true;
  }
  std::optional<T> pop() {                           // blocks while empty; nullopt once closed and drained
    std::unique_lock lk(m_);
    not_empty_.wait(lk, [&] { return !q_.empty() || closed_; });
    if (q_.empty()) return std::nullopt;
    T v = std::move(q_.front());
    q_.pop_front();
    lk.unlock();
    not_full_.notify_one();
    return v;
  }
  void close() {
    { std::lock_guard lk(m_); closed_ = true; }
    not_empty_.notify_all();
    not_full_.notify_all();
  }
 private:
  std::mutex m_;
  std::condition_variable not_empty_, not_full_;
  std::deque<T> q_;
  std::size_t cap_;
  bool closed_ = false;
};

//!
//! Design points interviewers look for: **bounded** (back-pressure, so a fast producer can't exhaust memory), **two condition variables** (producers and consumers wake only each other), **close/shutdown** semantics (consumers drain then exit; producers fail fast), moving values out, and notifying after unlocking.
//!
//! ### 5. Futures, promises, packaged tasks, async
//!

int futures_tour() {
  std::promise<int> p;  std::future<int> f = p.get_future();
  std::jthread t([&p] {
    try { p.set_value(6 * 7); } catch (...) { p.set_exception(std::current_exception()); }
  });
  int v = f.get();                                   // blocks; rethrows the worker's exception

  std::packaged_task<int()> task([] { return 1; });  // wraps a callable + its promise
  auto f2 = task.get_future();
  std::jthread runner(std::move(task));              // or push it into a pool's queue

  auto f3 = std::async(std::launch::async, [] { return 2; });   // new thread
  return v + f2.get() + f3.get();                    // 42 + 1 + 2
}

//!
//! - A `future` is one-shot: `get()` once (use `shared_future` for several readers). `wait_for(0s)` polls readiness.
//! - `std::async` without a policy may run **deferred** (lazily, in the thread that calls `get()`), so always pass `std::launch::async` if you want concurrency.
//! - The future returned by `std::async` **blocks in its destructor** until the task finishes, so `std::async(std::launch::async, f);` as a statement runs synchronously.
//! - Standard futures have no continuations (`then`) or `when_all`; that's what `std::execution` and libraries (Folly, Boost) provide.
//!
//! ### 6. A thread pool
//!

class ThreadPool {
 public:
  explicit ThreadPool(unsigned n) : q_(256) {
    for (unsigned i = 0; i < n; ++i)
      workers_.emplace_back([this] { while (auto task = q_.pop()) (*task)(); });
  }
  ~ThreadPool() { q_.close(); }                      // jthreads join after the queue drains
  template <class F>
  auto submit(F f) -> std::future<decltype(f())> {
    auto task = std::make_shared<std::packaged_task<decltype(f())()>>(std::move(f));
    auto fut = task->get_future();
    q_.push([task] { (*task)(); });
    return fut;
  }
 private:
  BlockingQueue<std::function<void()>> q_;
  std::vector<std::jthread> workers_;                // declared last: destroyed (joined) first
};

//!
//! Member order matters: `workers_` is destroyed before `q_`, so threads are joined while the queue still exists. Exceptions thrown by a task travel through its `packaged_task` into the future. Production pools add per-worker queues with **work stealing** (better locality, less contention), task priorities, and a way to run work inline when a waiting thread would otherwise block (to avoid pool-starvation deadlocks).
//!
//! ### 7. C++20 synchronisation primitives
//!
//! | Primitive | Behaviour | Use |
//! |---|---|---|
//! | `std::latch(n)` | `count_down()` n times; `wait()` releases when 0; single use | "start together", "wait for N initialisations" |
//! | `std::barrier(n, completion)` | `arrive_and_wait()`; when all n arrive, runs `completion` once, then a new phase begins | iterative algorithms with phases (sync per tile row, per time step) |
//! | `std::counting_semaphore<N>` / `binary_semaphore` | `acquire()` decrements (blocks at 0), `release()` increments; no owner | limit concurrent DMAs or connections, signal between threads |
//! | `atomic<T>::wait(old)` / `notify_one/all` | block until the value changes (futex) | low-level building block for the above |
//!
//! The lab checks that a barrier's completion function runs once per phase and that a semaphore with 2 permits never lets more than 2 "DMA" sections overlap.
//!
//! ### 8. `std::execution` (C++26)
//!
//! Senders/receivers (P2300) describe asynchronous work as composable values: a **scheduler** says where work runs, a **sender** describes work that will produce a value (or error, or stop), and **algorithms** compose senders without blocking threads.
//!
//! ```cpp
//! namespace ex = std::execution;
//! ex::sender auto work =
//!     ex::schedule(pool.get_scheduler())
//!   | ex::then([] { return load_tile(); })
//!   | ex::then([](Tile t) { return compute(t); });
//! auto both = ex::when_all(std::move(work), upload_weights());   // run concurrently
//! auto [result, ok] = std::this_thread::sync_wait(std::move(both)).value();
//! ```
//!
//! Compared with futures: no heap allocation or shared state per step, cancellation and errors propagate structurally, and the same pipeline can target a thread pool, an I/O loop or a GPU stream (NVIDIA's `stdexec` is the reference implementation).
//!
//! ### 9. Parallel algorithms
//!
//! `std::for_each(std::execution::par, v.begin(), v.end(), f)`, `std::reduce(std::execution::par_unseq, ...)` (C++17) parallelise standard algorithms. libstdc++ uses Intel TBB as the backend (link `-ltbb`); `par_unseq` also allows vectorisation, so `f` must not lock or allocate. They're good for coarse, embarrassingly parallel loops; for kernels you want explicit control ([CPU parallelism](../12-parallel-programming/02-cpu-parallelism.md)).
//!
//! ### 10. Choosing
//!
//! | Need | Use |
//! |---|---|
//! | protect shared data | `std::mutex` + `scoped_lock` |
//! | wait for a state change | `condition_variable` with a predicate (or `atomic::wait`) |
//! | hand work between threads | a bounded blocking queue (or an SPSC ring for one producer/consumer, [memory model](10-memory-model-and-atomics.md)) |
//! | run many small tasks | a thread pool |
//! | one result from another thread | `future` / `promise` / `packaged_task` |
//! | start N threads together, or wait for N events | `latch` |
//! | lock-step phases | `barrier` |
//! | cap concurrency | `counting_semaphore` |
//! | compose async pipelines | `std::execution` (C++26) or a library |
//! | lazy one-time initialisation | function-local `static`, or `std::call_once` |
//! | per-thread state | `thread_local` |
//!
//! ### 🔬 P2: Details for deep rounds
//!
//! **What a mutex really is.** On Linux, `std::mutex` is a `pthread_mutex_t` built on a **futex**: lock is one atomic CAS in user space when uncontended (~20 ns); under contention the thread spins briefly, then sleeps in the kernel via `futex(FUTEX_WAIT)`, and unlock wakes one waiter with `FUTEX_WAKE`. So uncontended mutexes are cheap; contention (and the context switches it causes) is what costs.
//!
//! **Priority inversion.** A low-priority thread holds a lock, a high-priority thread waits for it, and a medium-priority thread preempts the low one, so the high-priority thread waits indefinitely (the Mars Pathfinder bug). Real-time systems use priority inheritance mutexes (`PTHREAD_PRIO_INHERIT`) ([RTOS](../03-os/12-rtos.md)).
//!
//! **Thread-safe initialisation.** Function-local statics are initialised exactly once, thread-safely, using a guard variable plus a lock on the slow path; after initialisation the check is one acquire load. `std::call_once` is the explicit version for non-static state.
//!
//! **Sizing a pool.** CPU-bound work: one thread per core (oversubscription only adds context switches and cache thrashing). Blocking I/O: more threads, or better, asynchronous I/O. Pin threads (`pthread_setaffinity_np`) and allocate memory on the local NUMA node for latency-sensitive runtimes.
//!
//! **Finding concurrency bugs.** ThreadSanitizer finds data races and lock-order inversions (potential deadlocks) at run time with ~5–15× slowdown; Helgrind is the Valgrind equivalent; Clang's `-Wthread-safety` annotations (`GUARDED_BY(mu)`) check lock discipline at compile time ([sanitizers](../09-debugging-profiling/02-sanitizers.md)).
//!
//! ## In my work
//!
//! Accelerator host runtimes are concurrent systems: an API thread submits work, a worker thread builds command buffers, and a completion thread waits on device interrupts or polls a completion ring. The usual building blocks are exactly these: a bounded queue between submission and the worker (back-pressure when the device is saturated), a condition variable or semaphore for "run finished", futures or run handles that the user waits on (`run.wait()`), and a `counting_semaphore`-like limit on in-flight runs per hardware context. Shutdown ordering (stop accepting work, drain, join, then free device resources) is where most bugs live, so `jthread` + `stop_token` + RAII ordering of members matters.
//!
//! Prompts:
//! - Where would you use a semaphore vs a condition variable for "at most N runs in flight on the NPU"?
//! - What must happen, in order, when the runtime is destroyed while runs are still in flight?
//!
//! ## Across the industry
//!
//! | Ecosystem | Threads and tasks | Async composition |
//! |---|---|---|
//! | C++ standard | `jthread`, mutex/cv, futures, latch/barrier/semaphore | `std::execution` (C++26) |
//! | Intel TBB / oneTBB | task arena, work stealing, `parallel_for`, concurrent containers | flow graph |
//! | Folly / Boost.Asio | executors, `Future::thenValue` | coroutines |
//! | Rust | `std::thread`, `Mutex<T>` (data inside the lock), channels | `async`/`await` + Tokio |
//! | Go | goroutines, channels | built-in |
//! | CUDA | streams and events | CUDA graphs |
//!
//! Rust's `Mutex<T>` makes "the mutex protects this data" part of the type, which is the invariant C++ leaves to discipline (or to Clang's thread-safety annotations).
//!
//! ## Gotchas
//!
//! - Destroying a joinable `std::thread` terminates the program.
//! - Passing a reference to a thread without `std::ref` (it gets a copy); or passing a pointer to a local that dies first.
//! - `cv.wait(lk)` without a predicate.
//! - Changing the condition without holding the mutex before notifying.
//! - `std::async(f)` without `std::launch::async` may never run concurrently; discarding its future blocks.
//! - Calling `future::get()` twice.
//! - Holding a lock while calling a callback or doing I/O.
//! - An unnamed lock: `std::lock_guard<std::mutex>{m};` locks and unlocks within the statement, and `std::unique_lock<std::mutex>(m);` declares a new default-constructed lock *named* `m`. Neither protects anything. Always name it: `std::lock_guard g(m);`.
//! - Recursive locking of a `std::mutex`: deadlock (UB).
//!

//@ hide
thread_local int tl_calls = 0;

int main() {
  lab::section("the snippets above");
  CHECK(thread_basics() == 42);
  CHECK(cv_handoff());
  CHECK(futures_tour() == 45);

  lab::section("jthread and cooperative cancellation");
  std::atomic<int> ticks{0};
  bool callback_ran = false;
  {
    std::jthread worker([&](std::stop_token st) {
      std::stop_callback cb(st, [&] { callback_ran = true; });
      while (!st.stop_requested()) { ++ticks; std::this_thread::sleep_for(1ms); }
    });
    std::this_thread::sleep_for(20ms);
  }                                                  // destructor: request_stop() + join()
  CHECK(ticks.load() > 0 && callback_ran);

  lab::section("scoped_lock: no deadlock with opposite lock orders");
  Account a{{}, 1000}, b{{}, 1000};
  {
    std::jthread t1([&] { for (int i = 0; i < 10'000; ++i) transfer(a, b, 1); });
    std::jthread t2([&] { for (int i = 0; i < 10'000; ++i) transfer(b, a, 1); });
  }
  CHECK(a.balance == 1000 && b.balance == 1000);

  lab::section("bounded blocking queue: 2 producers, 2 consumers");
  BlockingQueue<int> q(8);
  std::atomic<long> consumed_sum{0};
  std::atomic<int> consumed{0};
  {
    std::vector<std::jthread> consumers;
    for (int c = 0; c < 2; ++c)
      consumers.emplace_back([&] { while (auto v = q.pop()) { consumed_sum += *v; ++consumed; } });
    {
      std::vector<std::jthread> producers;
      for (int p = 0; p < 2; ++p)
        producers.emplace_back([&, p] { for (int i = 1; i <= 5000; ++i) q.push(p * 100000 + i); });
    }                                                // producers joined
    q.close();                                       // consumers drain and exit
  }
  CHECK(consumed == 10000 && consumed_sum == 2L * 12'502'500 + 5000L * 100000);

  lab::section("thread pool with futures");
  {
    ThreadPool pool(3);
    std::vector<std::future<long>> parts;
    for (int chunk = 0; chunk < 8; ++chunk)
      parts.push_back(pool.submit([chunk] {
        long s = 0;
        for (long i = chunk * 1000L; i < (chunk + 1) * 1000L; ++i) s += i;
        return s;
      }));
    long total = 0;
    for (auto& f : parts) total += f.get();
    CHECK(total == 7999L * 8000 / 2);
    auto failing = pool.submit([]() -> int { throw std::runtime_error("kernel failed"); });
    try { failing.get(); CHECK(false); } catch (const std::runtime_error& e) { CHECK(std::string(e.what()) == "kernel failed"); }
  }

  lab::section("latch, barrier, counting_semaphore");
  std::latch ready(3);
  std::atomic<int> phase_sum{0};
  int phases_completed = 0;
  std::barrier sync(3, [&]() noexcept { ++phases_completed; });   // runs once per phase
  std::counting_semaphore<2> dma_slots(2);                       // at most 2 concurrent "DMAs"
  std::atomic<int> in_flight{0}, max_in_flight{0};
  {
    std::vector<std::jthread> ts;
    for (int t = 0; t < 3; ++t)
      ts.emplace_back([&, t] {
        ready.count_down();
        ready.wait();                                // everyone starts together
        for (int phase = 0; phase < 4; ++phase) {
          phase_sum += t;
          sync.arrive_and_wait();                    // nobody starts phase n+1 early
        }
        for (int k = 0; k < 5; ++k) {
          dma_slots.acquire();
          int now = ++in_flight;
          int prev = max_in_flight.load();
          while (now > prev && !max_in_flight.compare_exchange_weak(prev, now)) {}
          std::this_thread::sleep_for(1ms);
          --in_flight;
          dma_slots.release();
        }
      });
  }
  CHECK(phases_completed == 4 && phase_sum == 4 * (0 + 1 + 2));
  CHECK(max_in_flight <= 2);

  lab::section("shared_mutex: many readers, one writer");
  std::shared_mutex rw;
  std::vector<int> table(100, 1);
  std::atomic<long> reads{0};
  {
    std::vector<std::jthread> ts;
    for (int r = 0; r < 3; ++r)
      ts.emplace_back([&] { for (int i = 0; i < 2000; ++i) { std::shared_lock lk(rw); reads += table[i % 100]; } });
    ts.emplace_back([&] { for (int i = 0; i < 200; ++i) { std::unique_lock lk(rw); table[i % 100] = 1; } });
  }
  CHECK(reads == 6000);

  lab::section("call_once and thread_local");
  std::once_flag once;
  std::atomic<int> inits{0};
  {
    std::vector<std::jthread> ts;
    for (int t = 0; t < 4; ++t)
      ts.emplace_back([&] { std::call_once(once, [&] { ++inits; }); ++tl_calls; CHECK(tl_calls == 1); });
  }
  CHECK(inits == 1 && tl_calls == 0);                // main thread's copy untouched

  lab::section("std::async");
  auto fut = std::async(std::launch::async, [] { return 6 * 7; });
  CHECK(fut.get() == 42);

  return lab::finish();
}
//@ show

//! ## Lab
//!
//! **This page is the lab.** It's generated from [`11-concurrency-library.cpp`](11-concurrency-library.cpp), and every code block above except `std::execution` (not in GCC 13's library) is compiled from that file. Its hidden `main()` runs the snippets, a `jthread` with a `stop_callback`, money transfers between two accounts in opposite lock orders, 10,000 items through the bounded queue with two producers and two consumers, sums through the thread pool (including an exception), a latch, a barrier with a completion step, a semaphore, a `shared_mutex`, `call_once` and `thread_local`. It's TSan-clean.
//!
//! Predict before running:
//! 1. Replace `scoped_lock` in `transfer` with two `lock_guard`s in argument order. What happens, and what does TSan report?
//! 2. In `BlockingQueue::pop`, replace the predicate wait with `if (q_.empty()) not_empty_.wait(lk);`. Which bug can now happen?
//! 3. Move `workers_` above `q_` in `ThreadPool`. What goes wrong on destruction?
//!
//! ## Recall
//! - Q:: What happens if a joinable std::thread is destroyed? ;; A:: std::terminate is called.
//! - Q:: What does std::jthread add? ;; A:: It joins in its destructor and passes a std::stop_token for cooperative cancellation (request_stop on destruction).
//! - Q:: How do you pass a reference argument to a std::thread? ;; A:: Wrap it in std::ref; arguments are otherwise decay-copied into the thread.
//! - Q:: lock_guard vs unique_lock vs scoped_lock? ;; A:: lock_guard: plain RAII lock. unique_lock: movable, unlockable, deferred/timed, needed by condition_variable. scoped_lock: locks several mutexes at once without deadlock.
//! - Q:: Why wait on a condition variable with a predicate? ;; A:: To handle spurious wakeups and notifications sent before waiting; the predicate re-checks the shared state under the mutex.
//! - Q:: Why must the condition be changed while holding the mutex? ;; A:: Otherwise the waiter can check the predicate, the change and notify happen, and then the waiter sleeps: a lost wakeup.
//! - Q:: What's special about the future returned by std::async? ;; A:: Its destructor blocks until the task finishes (and without launch::async the task may be deferred).
//! - Q:: How does an exception get from a worker to the caller via futures? ;; A:: packaged_task/promise stores it (set_exception); future::get() rethrows it.
//! - Q:: latch vs barrier? ;; A:: latch: single-use countdown. barrier: reusable across phases, with an optional completion function run once per phase.
//! - Q:: What does counting_semaphore model? ;; A:: A pool of N permits: acquire blocks when none are left, release returns one; it has no owner.
//! - Q:: Why bound a producer-consumer queue? ;; A:: Back-pressure: a fast producer blocks instead of exhausting memory.
//! - Q:: What does std::execution (C++26) provide? ;; A:: Senders/receivers: composable descriptions of async work (schedule, then, when_all) with structured errors and cancellation, run on any scheduler.
//! - Q:: What's wrong with `std::lock_guard<std::mutex>{m};` on its own line? ;; A:: It's a temporary: it locks and unlocks within the statement, so nothing after it is protected. Name the lock.
//!
//! ## You can now…
//! - [ ] Manage thread lifetimes with jthread and cancel work with stop tokens
//! - [ ] Choose mutex and lock types and avoid deadlock
//! - [ ] Use condition variables correctly and explain lost and spurious wakeups
//! - [ ] Write a bounded blocking queue and a thread pool from scratch
//! - [ ] Use futures, promises, packaged_task and async, including exception propagation
//! - [ ] Use latch, barrier and counting_semaphore, and explain what std::execution adds
//!
//! ## References
//! - A. Williams, *C++ Concurrency in Action* (2nd ed.), chapters 2–4, 9
//! - cppreference: Thread support library; P2300 (std::execution)
//! - U. Drepper, "Futexes Are Tricky"
