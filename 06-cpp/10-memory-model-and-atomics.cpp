//! ---
//! title: "Memory model and atomics"
//! tier: core
//! crash: 72h
//! roles: [all]
//! status: draft         # stub → p0 → draft → reviewed
//! recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
//! last_tested: null
//! last_verified: null   # for industry facts
//! ---

//@ hide
// This file is the page AND the lab: tools/literate.py turns the //! lines into
// 10-memory-model-and-atomics.md, and CMake (labs/cpp) builds and runs it as a test.
//   g++ -std=c++23 -O2 -pthread 06-cpp/10-memory-model-and-atomics.cpp -latomic && ./a.out
#include <atomic>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <memory>
#include <new>
#include <optional>
#include <thread>
#include <vector>

#include "../labs/cpp/lab.hpp"

#if defined(__SANITIZE_THREAD__)
#define LAB_TSAN 1
#elif defined(__has_feature)
#if __has_feature(thread_sanitizer)
#define LAB_TSAN 1
#endif
#endif
#ifndef LAB_TSAN
#define LAB_TSAN 0
#endif
//@ show

//!
//! # Memory model and atomics
//!
//! > **Prereqs:** [coherence and consistency](../02-computer-architecture/07-coherence-and-consistency.md), [atomics and synchronisation (OS)](../03-os/04-atomics-and-synchronization.md), [object model](06-object-model-and-abi.md) · **Home of:** the C++ memory model: data races, happens-before, memory orders, fences, CAS loops and ABA, litmus tests, mapping to x86/ARM/RISC-V, false sharing, SPSC ring buffers · **Used by:** [concurrency library](11-concurrency-library.md), [systems data structures](../07-dsa/14-system-data-structures.md), [CPU parallelism](../12-parallel-programming/02-cpu-parallelism.md)
//!
//! ## ⚡ 2-minute version
//! <!-- p0:start -->
//! **TL;DR**
//! - Two threads accessing the same non-atomic memory location, at least one writing, without happens-before ordering is a **data race: undefined behaviour** for the whole program, not just "a stale value".
//! - **happens-before** = sequenced-before (program order in one thread) + **synchronizes-with** across threads. A **release** store and an **acquire** load that reads its value synchronize: everything written before the release is visible after the acquire. Mutex unlock/lock and thread start/join do the same.
//! - Orders: `relaxed` = atomicity only (counters, statistics); `acquire`/`release` = one-way publication (flags, queues, locks); `seq_cst` (the default) = acquire/release + one global order of all seq_cst operations, needed when two threads each store one variable and load the other (the store-buffering pattern).
//! - On **x86** (TSO), acquire loads and release stores are plain `mov`s; only seq_cst stores (`xchg`) and RMWs (`lock` prefix) cost extra. On **ARM**, acquire/release are `ldar`/`stlr` and relaxed code really is reordered, so **code that "works on x86" can fail on ARM**.
//! - **False sharing**: threads writing different variables in the same 64-byte cache line make the line bounce between cores (the lab measures 9× slower). Give each hot variable its own line with `alignas(64)`.
//!
//! **Must-know numbers**
//! - Cache line: 64 B on x86 and most ARM (128 B on Apple M-series and some POWER); `std::hardware_destructive_interference_size`.
//! - Uncontended atomic RMW: ~5–20 ns; contended across cores: 50–200 ns per operation as the line migrates.
//!
//! <details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>
//!
//! 1. *Explain acquire and release with an example.* — Producer writes `data`, then `ready.store(true, release)`. Consumer spins on `ready.load(acquire)`; once it reads true, it's guaranteed to see `data`. Release stops earlier reads/writes from moving after it; acquire stops later ones from moving before it; together they form a happens-before edge.
//! 2. *Design a lock-free single-producer single-consumer queue.* — A power-of-two ring with `head` (written only by the consumer) and `tail` (written only by the producer). Producer: write the slot, then `tail.store(t+1, release)`; check for space with `head.load(acquire)`. Consumer: `tail.load(acquire)`, read the slot, then `head.store(h+1, release)`. Put head and tail on separate cache lines and cache the other side's index locally. No CAS needed. (Full code below.)
//! 3. *When is memory_order_relaxed enough?* — When the atomic variable itself is the only shared state and nobody uses its value to decide whether other data is ready: event counters, statistics, unique-ID generators, a "stop" flag whose only effect is to end a loop (if no data is handed over with it).
//!
//! </details>
//! <!-- p0:end -->
//!
//! ---
//!
//! ## Why it exists
//!
//! To make single-threaded code fast, compilers reorder, merge and delete memory operations, and CPUs execute out of order and buffer stores. In one thread this is invisible (the "as-if" rule). Between threads it isn't: another core can observe your writes in a different order from the one you wrote them in, or not at all. Before C++11, multithreaded C++ relied on compiler- and platform-specific rules. The C++11 memory model defines exactly which outcomes are allowed and gives you `std::atomic` with explicit orderings, so you can write portable lock-free code, ring buffers shared with other threads or devices, and fast synchronisation, and so compilers know which optimisations are still legal. It's a classic deep-dive interview topic for systems, runtime and kernel roles.
//!
//! ## Mental model
//!
//! Each core writes into its own **store buffer** before the write reaches the shared cache, and may execute later loads before earlier stores complete. So a thread's writes become visible to other cores late and, on weaker machines, out of order.
//!
//! ```
//!   core 0                         core 1
//!   data = 42 ─► [store buffer] ─┐      while (!ready) {}   ◄── may see ready == true...
//!   ready = 1 ─► [store buffer] ─┤      print(data)         ◄── ...but data == 0 (no ordering)
//!                                ▼
//!                     shared L2/L3 (coherent)
//!
//!   With release/acquire:
//!   data = 42                         r = ready.load(acquire)  ──┐
//!   ready.store(1, release) ──synchronizes-with (reads 1)────────┘
//!      "everything above me is visible to whoever sees me"        "nothing below me runs before me"
//! ```
//!
//! Analogy: postal mail between offices. Within one office letters are written in order, but the post may deliver them out of order unless you mark one "deliver after everything I sent before" (release) and the recipient promises "open nothing else until this one arrives" (acquire). Sequential consistency is a single global post office where everyone agrees on one order for all marked letters.
//!
//! **Where the analogy breaks:** relaxed atomics are letters with no ordering promise at all, yet each letter still arrives intact (atomicity), and all offices agree on the order of letters about the *same* topic (each atomic variable has a single modification order).
//!
//! ## Core concepts
//!
//! ### 1. Data races and memory locations
//!
//! A **data race** is two accesses to the same **memory location** from different threads, at least one a write, at least one non-atomic, and not ordered by happens-before. The behaviour of the entire program is undefined: the compiler may assume it never happens, so it can keep a variable in a register forever (`while (!done) {}` becomes an infinite loop), tear a 64-bit write, or invent stores.
//!
//! A memory location is a scalar object or a maximal sequence of adjacent non-zero-width **bit-fields**. Two threads writing different bit-fields of the same struct race; two threads writing different `char` members don't.
//!
//! ### 2. `std::atomic`
//!

int atomic_api_tour() {
  std::atomic<int> n{0};
  n.store(1, std::memory_order_release);
  int v = n.load(std::memory_order_acquire);
  int old = n.exchange(5);                            // seq_cst by default
  n.fetch_add(1, std::memory_order_relaxed);          // also fetch_sub/and/or/xor; floating point since C++20
  int expected = 6;
  bool ok = n.compare_exchange_strong(expected, 7);   // n == expected → n = 7; else expected = n
  n.notify_one();                                     // C++20: wakes a thread blocked in n.wait(old_value)
  return v + old + ok + n.load();                     // 1 + 1 + 1 + 7
}

//!
//! - Every operation is **atomic** (indivisible), and all threads agree on a single **modification order** per atomic variable, whatever the memory order.
//! - `std::atomic<T>` works for any trivially copyable `T`. It's **lock-free** for sizes the hardware supports (1, 2, 4, 8 and usually 16 bytes); bigger types use a hidden lock table in libatomic (the lab's 64-byte struct isn't lock-free). Check `std::atomic<T>::is_always_lock_free`; lock-based atomics aren't safe in signal handlers or across processes.
//! - `std::atomic_ref<T>` (C++20) performs atomic operations on a plain object, e.g. a histogram bin in an ordinary array.
//! - `std::atomic_flag` is the only type guaranteed lock-free everywhere.
//! - `operator++`, `operator=` and implicit conversions on atomics are `seq_cst` operations; explicit calls make the ordering visible in code review.
//!
//! ### 3. Happens-before
//!
//! - **Sequenced-before:** within one thread, program order (with caveats for unsequenced expressions).
//! - **Synchronizes-with:** a release operation on atomic M and an acquire operation on M that reads the value written by that release (or by a later RMW in its release sequence). Also: `mutex::unlock` → next `lock`; `std::thread` constructor → start of the thread function; end of a thread → `join` returning; `promise::set_value` → `future::get`.
//! - **Happens-before** is the transitive closure of the two. If A happens-before B, then B sees A's effects (or later ones), and A doesn't see B's.
//!
//! The practical rule: **every hand-over of data between threads needs a release on the giving side and an acquire on the receiving side**, either explicit (atomics) or inside a library primitive (mutex, queue, future).
//!
//! ### 4. Memory orders
//!
//! | Order | Applies to | Guarantees | Typical use |
//! |---|---|---|---|
//! | `relaxed` | any | atomicity and per-variable modification order only | counters, statistics, IDs |
//! | `acquire` | loads, RMW | no later read/write moves before it | reading a flag/index before reading published data |
//! | `release` | stores, RMW | no earlier read/write moves after it | publishing data, unlocking |
//! | `acq_rel` | RMW | both | lock-free updates that both consume and publish (CAS on a shared pointer) |
//! | `seq_cst` | any (default) | acquire/release + a single total order of all seq_cst operations that every thread agrees on | Dekker/Peterson-style mutual exclusion, "store mine, then read yours" |
//! | `consume` | loads | ordering only for data-dependent reads | effectively deprecated: compilers treat it as acquire |
//!
//! The three canonical **litmus tests** (all initially 0):
//!
//! | Test | Thread 1 | Thread 2 | Forbidden outcome | Weakest order that forbids it |
//! |---|---|---|---|---|
//! | **MP** (message passing) | `data = 1; flag.store(1)` | `r1 = flag.load(); r2 = data` | r1 == 1, r2 == 0 | release store + acquire load |
//! | **SB** (store buffering) | `x.store(1); r1 = y.load()` | `y.store(1); r2 = x.load()` | r1 == 0, r2 == 0 | **seq_cst** on all four |
//! | **IRIW** (independent reads of independent writes) | writers to x and y in two threads; two readers read them in opposite orders | | readers disagree on the order | seq_cst (matters on POWER, not on x86/ARMv8) |
//!
//! SB is the one that surprises people: even release/acquire allows both loads to read 0, because each store can sit in its core's store buffer while the following load runs. The lab runs SB 100,000 times on x86: relaxed and release/acquire both produce r1 == r2 == 0 a few hundred times; seq_cst never does.
//!
//! The test as code (it's run 100,000 times per ordering in the lab below):

// x = 1; r1 = y;   ||   y = 1; r2 = x;     Can r1 == r2 == 0 ?
template <std::memory_order StoreOrder, std::memory_order LoadOrder>
int store_buffering(int rounds) {
  std::atomic<int> x{0}, y{0}, start{0}, done{0};
  int r2 = 0, both_zero = 0;
  std::thread other([&] {
    for (int r = 1; r <= rounds; ++r) {
      while (start.load(std::memory_order_acquire) != r) {}
      y.store(1, StoreOrder);
      r2 = x.load(LoadOrder);
      done.store(r, std::memory_order_release);
    }
  });
  for (int r = 1; r <= rounds; ++r) {
    x.store(0, std::memory_order_relaxed);
    y.store(0, std::memory_order_relaxed);
    start.store(r, std::memory_order_release);
    x.store(1, StoreOrder);
    int r1 = y.load(LoadOrder);
    while (done.load(std::memory_order_acquire) != r) {}
    if (r1 == 0 && r2 == 0) ++both_zero;
  }
  other.join();
  return both_zero;
}

//!
//! ### 5. Fences
//!
//! `std::atomic_thread_fence(order)` orders the surrounding *relaxed* operations without being attached to one variable:
//!

// Producer publishes two buffers with release stores on two flags; the consumer
// checks both flags with cheap relaxed loads and pays for one acquire fence.
struct TwoBuffers {
  int data_a = 0, data_b = 0;
  std::atomic<bool> a{false}, b{false};
  void produce() {
    data_a = 1;  a.store(true, std::memory_order_release);
    data_b = 2;  b.store(true, std::memory_order_release);
  }
  std::optional<int> try_consume() {
    if (a.load(std::memory_order_relaxed) && b.load(std::memory_order_relaxed)) {
      std::atomic_thread_fence(std::memory_order_acquire);   // pairs with both releases
      return data_a + data_b;
    }
    return std::nullopt;
  }
};

//!
//! ThreadSanitizer doesn't model standalone fences (GCC warns with `-Wtsan`), so fence-based code can show false races under TSan; the lab runs this example single-threaded in TSan builds.
//!
//! A release fence followed by a relaxed store synchronizes with an acquire load (or acquire fence after a relaxed load) that reads that store. Fences are useful to batch the cost of ordering, and they're how kernel and driver code (`smp_rmb`, `smp_wmb`) is mapped to C++. `std::atomic_signal_fence` only restrains the compiler (for signal handlers on the same thread).
//!
//! ### 6. Read-modify-write, CAS loops and ABA
//!
//! `compare_exchange_weak(expected, desired)` atomically replaces the value with `desired` if it equals `expected`; otherwise it loads the current value into `expected`. The **weak** form may fail spuriously (on LL/SC machines like ARM and RISC-V, an interrupt or cache eviction breaks the reservation), so it belongs in a loop; **strong** never fails spuriously (it's a loop internally on LL/SC) and is used when a failure means "someone else won" and you won't retry.
//!

void atomic_max(std::atomic<int>& a, int v) {
  int cur = a.load(std::memory_order_relaxed);
  while (cur < v && !a.compare_exchange_weak(cur, v, std::memory_order_relaxed)) {
    // on failure, compare_exchange_weak reloaded cur; the loop re-checks it
  }
}

//!
//! **ABA:** a lock-free stack pops by CAS-ing `head` from A to A→next. If between your load and your CAS another thread pops A, pops B, and pushes A back, `head == A` again and your CAS succeeds, installing a stale `next`. Fixes: a version counter next to the pointer (16-byte CAS, `cmpxchg16b`), hazard pointers or RCU (both in C++26), or epoch-based reclamation. Never free memory that another thread might still be reading inside a lock-free structure without one of these.
//!
//! **Progress guarantees:** *wait-free* (every thread finishes in a bounded number of steps: `fetch_add` on x86), *lock-free* (some thread always makes progress: CAS loops), *obstruction-free*, and *blocking* (mutexes). Lock-free isn't automatically faster than a mutex under contention; it's about never blocking on a descheduled thread.
//!
//! ### 7. Mapping to hardware
//!
//! | C++ operation | x86-64 (TSO) | ARMv8 / AArch64 | RISC-V (RVWMO) |
//! |---|---|---|---|
//! | load relaxed | `mov` | `ldr` | `l{w,d}` |
//! | load acquire | `mov` | `ldar` (or `ldapr`, v8.3) | `l{w,d}; fence r,rw` |
//! | load seq_cst | `mov` | `ldar` | `fence rw,rw; l{w,d}; fence r,rw` |
//! | store relaxed | `mov` | `str` | `s{w,d}` |
//! | store release | `mov` | `stlr` | `fence rw,w; s{w,d}` |
//! | store seq_cst | `xchg` (or `mov; mfence`) | `stlr` | `fence rw,w; s{w,d}` (+ fences) |
//! | RMW (any order) | `lock xadd` / `lock cmpxchg` | `ldaxr/stlxr` loop, or LSE `ldaddal`, `casal` | `amoadd.w.aqrl`, `lr/sc` |
//! | fence acquire/release | nothing (compiler barrier) | `dmb ishld` / `dmb ish` | `fence r,rw` / `fence rw,w` |
//! | fence seq_cst | `mfence` | `dmb ish` | `fence rw,rw` |
//!
//! x86 is **TSO** (total store order): the only reordering is a store followed by a load to a different address (the store buffer), which is exactly why only seq_cst stores pay. ARM and RISC-V are weakly ordered: relaxed operations really are reordered by the hardware, so missing acquire/release shows up as rare corruption on ARM servers, phones and NPUs' control processors while "working" on x86 developers' laptops. Test concurrent code on ARM or under TSan.
//!
//! ### 8. False sharing
//!
//! Coherence works on whole cache lines. If thread 1 writes `a` and thread 2 writes `b` and they share a 64-byte line, each write invalidates the other core's copy and the line ping-pongs. The lab's two relaxed counters take 254 ms in one line and 28 ms on separate lines (9×) on a 2-core VM.
//!

constexpr std::size_t kLine = 64;  // std::hardware_destructive_interference_size on x86-64

struct SameLine { std::atomic<std::uint64_t> a{0}, b{0}; };
struct Padded { alignas(kLine) std::atomic<std::uint64_t> a{0}; alignas(kLine) std::atomic<std::uint64_t> b{0}; };
template <class Counters>
double hammer(int iters) {
  Counters c;
  auto t0 = std::chrono::steady_clock::now();
  std::thread t1([&] { for (int i = 0; i < iters; ++i) c.a.fetch_add(1, std::memory_order_relaxed); });
  std::thread t2([&] { for (int i = 0; i < iters; ++i) c.b.fetch_add(1, std::memory_order_relaxed); });
  t1.join(); t2.join();
  return std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
}

//!
//! Use `std::hardware_destructive_interference_size` where available (GCC warns it may vary between compiler flags, so many projects hard-code 64 or 128). Typical victims: per-thread counters in an array, the head and tail of a queue, a lock next to the data it protects, and `std::vector<std::atomic<int>>` indexed by thread ID.
//!
//! ### 9. Spinlocks, done right
//!

class SpinLock {
  std::atomic<bool> locked_{false};
 public:
  void lock() {
    while (locked_.exchange(true, std::memory_order_acquire)) {     // try to take it
      while (locked_.load(std::memory_order_relaxed)) locked_.wait(true, std::memory_order_relaxed);
    }
  }
  void unlock() { locked_.store(false, std::memory_order_release); locked_.notify_one(); }
};

//!
//! Test-and-test-and-set spins on loads (the line stays shared in every waiter's cache) instead of hammering it with RMWs. A busy-spin loop should contain `_mm_pause()`/`yield` hints, and should block (`wait`, futex) after a short spin. In user space a `std::mutex` (which already spins briefly, then sleeps in the kernel) is usually the better choice; spinlocks fit when critical sections are tiny and threads are pinned to cores.
//!
//! ### 10. `volatile` is not for threads
//!
//! `volatile` tells the compiler every access has a side effect and must happen exactly as written: right for **memory-mapped I/O** registers and `setjmp`. It gives **no atomicity and no inter-thread ordering**, and the CPU can still reorder the accesses. Use `std::atomic` for threads, `volatile` (plus hardware barriers) for device registers ([MMIO](../05-embedded-software/02-mmio-and-isrs.md)). Java's `volatile` is a different thing (roughly `seq_cst`).
//!
//! ### Running example: SPSC ring between a host thread and a device-polling thread
//!

template <class T, std::size_t N>
class SpscRing {
  static_assert((N & (N - 1)) == 0, "N must be a power of two");
 public:
  bool push(const T& v) {
    const std::size_t t = tail_.load(std::memory_order_relaxed);   // only we write tail
    if (t - head_cache_ == N) {                                    // looks full: refresh
      head_cache_ = head_.load(std::memory_order_acquire);         // sync with pop's release
      if (t - head_cache_ == N) return false;
    }
    buf_[t & (N - 1)] = v;                                         // write the slot...
    tail_.store(t + 1, std::memory_order_release);                 // ...then publish it
    return true;
  }
  std::optional<T> pop() {
    const std::size_t h = head_.load(std::memory_order_relaxed);   // only we write head
    if (h == tail_cache_) {                                        // looks empty: refresh
      tail_cache_ = tail_.load(std::memory_order_acquire);         // sync with push's release
      if (h == tail_cache_) return std::nullopt;
    }
    T v = buf_[h & (N - 1)];                                       // read the slot...
    head_.store(h + 1, std::memory_order_release);                 // ...then free it
    return v;
  }
 private:
  alignas(kLine) std::atomic<std::size_t> head_{0};   // written by consumer
  alignas(kLine) std::size_t tail_cache_ = 0;         // consumer's private copy of tail
  alignas(kLine) std::atomic<std::size_t> tail_{0};   // written by producer
  alignas(kLine) std::size_t head_cache_ = 0;         // producer's private copy of head
  alignas(kLine) T buf_[N];
};

//!
//! Why each piece is there:
//! - **release on `tail_` / acquire in `pop`**: the slot write happens-before the consumer reads it (MP pattern).
//! - **release on `head_` / acquire in `push`**: the consumer's read of a slot happens-before the producer overwrites it (otherwise the producer could overwrite a slot that's still being read).
//! - **relaxed loads of your own index**: only you write it, so you always see your latest value.
//! - **Free-running indices** (never wrapped, masked on access): full is `tail - head == N`, empty is `head == tail`, no wasted slot; `size_t` wrap-around is harmless with unsigned subtraction.
//! - **Cached remote index and separate cache lines**: in the steady state each side touches only its own lines and re-reads the other side's index only when it looks full/empty. Without the caches and padding, throughput drops several-fold from coherence traffic.
//!
//! The lab pushes 2 M items through a 1024-slot ring between two threads, checks order and sum, and runs clean under TSan (about 15 M items/s on the 2-core build VM without sanitizers; batching several items per index update goes much higher).
//!
//! **A real host↔device ring needs more.** When the consumer is a device (an NPU's command processor, a NIC), C++ atomics only order the CPU's view. You also need memory the device can see coherently (or explicit cache flush/invalidate around DMA), a device-visible write barrier before ringing the doorbell (`dma_wmb()`/`wmb()` in Linux, `dmb oshst`/`dsb` on ARM), and an MMIO write to notify the device ([caches, DMA and coherence](../04-embedded-architecture/06-caches-dma-coherence.md)).
//!
//! ### 🔬 P2: The hard parts
//!
//! **Release sequences.** After a release store to M, subsequent RMW operations on M by any thread (e.g. `fetch_add`) continue the release sequence, so an acquire load that reads a value written by one of those RMWs still synchronizes with the original release. This is what makes reference counting work: each decrement is `fetch_sub(1, release)`, and the thread that reaches zero does an `acquire` fence before deleting, so it sees every other thread's last use of the object.
//!
//! **`memory_order_consume` failed.** It was meant to give acquire-like ordering for data-dependent loads only (free on ARM and POWER thanks to address dependencies), as used by RCU. Tracking dependencies through the optimiser proved impractical; every compiler promotes it to acquire, and it's deprecated in C++26.
//!
//! **Out-of-thin-air values.** The formal model technically allows relaxed programs like `r1 = x; y = r1;` ‖ `r2 = y; x = r2;` to produce `x == y == 42` from nothing. No real hardware or compiler does it, the standard has a non-normative note saying it shouldn't happen, and fixing the formal model is an open research problem.
//!
//! **Mixing seq_cst with weaker orders.** The single total order covers only seq_cst operations. A seq_cst fence between relaxed operations has subtle semantics, and C++20 (P0668) weakened the guarantees of seq_cst to match what POWER and ARM implementations actually provide. Rule: either use seq_cst consistently for the variables involved in an SB-style protocol, or prove every edge with release/acquire.
//!
//! **Compilers and atomics.** Compilers may in theory merge adjacent relaxed operations (two `fetch_add(1)` → one `fetch_add(2)`) or hoist relaxed loads out of loops, but mainstream compilers are conservative: they treat atomics almost like `volatile`. Don't rely on either direction; express the ordering you need.
//!
//! **GPU and accelerator memory models** add **scopes**: a release/acquire may be scoped to a thread block (`cta`), the GPU (`gpu`) or the whole system (`sys`), with cost increasing with scope. CUDA's `cuda::atomic_ref<T, cuda::thread_scope_device>` and the PTX memory model formalise this ([GPU architecture](../11-accelerators/03-gpu-architecture.md)).
//!
//! ## In my work
//!
//! - **Host runtime queues:** command submission and completion paths between the API thread, a worker thread and an interrupt/poll thread use SPSC or MPSC rings; completion records are published with release and consumed with acquire. A missing acquire shows up as reading a stale status field, only on ARM hosts.
//! - **Device-shared memory:** a ring shared with an NPU's firmware also needs the buffer mapped device-coherent (or flushed), a write barrier before the doorbell MMIO write, and the device's own memory ordering on its side. C++ atomics are necessary but not sufficient.
//! - **Statistics:** per-thread counters (bytes DMA'd, kernels launched) are relaxed and padded to cache lines, then summed when read.
//! - **Compiler internals:** LLVM's `ManagedStatic` and pass registries use atomics with acquire/release for lazy initialisation (double-checked locking, done correctly).
//!
//! Prompts:
//! - How do host-side runtime structures (command queues, completion rings) use acquire/release with memory shared with a device, and what else must happen before the device sees the data?
//! - Why does device-shared memory need more than C++ atomics (cache coherence, DMA ordering, MMIO ordering)?
//!
//! ## Across the industry
//!
//! | Language / platform | Model |
//! |---|---|
//! | C++ / C | C++11 memory model: atomics with explicit orders |
//! | Rust | the same orders as C++ (`Ordering::Relaxed/Acquire/Release/AcqRel/SeqCst`) |
//! | Java | JMM: `volatile` ≈ seq_cst; `VarHandle` adds acquire/release/opaque |
//! | Go | "happens-before" via channels and `sync/atomic` (seq_cst) |
//! | Linux kernel | LKMM: `READ_ONCE`/`WRITE_ONCE`, `smp_load_acquire`/`smp_store_release`, `smp_mb`, RCU |
//! | CUDA / PTX | scoped memory model (cta, cluster, gpu, sys) |
//! | Hardware | x86 TSO; ARMv8 and RISC-V RVWMO weak but multi-copy atomic; POWER weak, not multi-copy atomic |
//!
//! ## Gotchas
//!
//! - **`volatile` for synchronisation** (it isn't).
//! - **Relaxed load of a flag that publishes data** (needs acquire).
//! - **Testing only on x86**: reordering bugs appear on ARM.
//! - **Atomics written by different threads in the same cache line.**
//! - **Bit-fields written by different threads** race (one memory location).
//! - **Check-then-act with atomics**: `if (a.load() == 0) a.store(1);` is two operations; use CAS or `exchange`.
//! - **`compare_exchange_weak` outside a loop.**
//! - **Lock-free structures that free nodes** without hazard pointers/epochs (use-after-free, ABA).
//! - **`std::atomic<BigStruct>`** silently uses a lock.
//! - **Busy-spinning without `pause`/backoff** on oversubscribed cores.
//!
//@ hide
int main() {
  lab::section("the atomic API");
  CHECK(atomic_api_tour() == 10);

  lab::section("lock-freedom");
  CHECK(std::atomic<int>::is_always_lock_free && std::atomic<void*>::is_always_lock_free);
  struct Big { char b[64]; };
  std::atomic<Big> big{};
  std::printf("  atomic<64-byte struct> lock-free: %s (uses a lock table)\n", big.is_lock_free() ? "yes" : "no");

  lab::section("message passing with release/acquire");
  for (int trial = 0; trial < 1000; ++trial) {
    int data = 0;
    std::atomic<bool> ready{false};
    std::thread producer([&] { data = 42; ready.store(true, std::memory_order_release); });
    while (!ready.load(std::memory_order_acquire)) {}
    if (data != 42) { CHECK(false); break; }
    producer.join();
  }
  CHECK(true);

  lab::section("relaxed flags + one acquire fence");
  {
    TwoBuffers tb;
#if LAB_TSAN
    tb.produce();  // TSan doesn't model fences: run it single-threaded under TSan
    CHECK(tb.try_consume() == 3);
#else
    std::thread producer([&] { tb.produce(); });
    std::optional<int> got;
    while (!(got = tb.try_consume())) {}
    producer.join();
    CHECK(*got == 3);
#endif
  }

  lab::section("SPSC ring buffer: 2M items host → 'device' thread");
  constexpr std::uint64_t kItems = 2'000'000;
  auto ring = std::make_unique<SpscRing<std::uint64_t, 1024>>();
  std::uint64_t sum = 0; bool in_order = true;
  auto t0 = std::chrono::steady_clock::now();
  std::thread consumer([&] {
    std::uint64_t expect = 0;
    while (expect < kItems) {
      if (auto v = ring->pop()) { in_order &= *v == expect; sum += *v; ++expect; }
    }
  });
  for (std::uint64_t i = 0; i < kItems;) if (ring->push(i)) ++i;
  consumer.join();
  double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
  std::printf("  %.1f M items/s\n", kItems / ms / 1000.0);
  CHECK(in_order && sum == kItems * (kItems - 1) / 2);

  lab::section("relaxed counter from 4 threads");
  std::atomic<int> hits{0};
  std::atomic<int> best{0};
  std::vector<std::thread> ts;
  for (int t = 0; t < 4; ++t)
    ts.emplace_back([&, t] { for (int i = 0; i < 100'000; ++i) { hits.fetch_add(1, std::memory_order_relaxed); atomic_max(best, t * 1000 + i % 1000); } });
  for (auto& t : ts) t.join();
  CHECK(hits.load() == 400'000 && best.load() == 3999);

  lab::section("spinlock protecting a plain counter");
  SpinLock lk;
  long plain = 0;
  ts.clear();
  for (int t = 0; t < 4; ++t)
    ts.emplace_back([&] { for (int i = 0; i < 50'000; ++i) { lk.lock(); ++plain; lk.unlock(); } });
  for (auto& t : ts) t.join();
  CHECK(plain == 200'000);

  lab::section("store-buffering litmus test");
  constexpr int kRounds = 100'000;
  int relaxed = store_buffering<std::memory_order_relaxed, std::memory_order_relaxed>(kRounds);
  int acq_rel = store_buffering<std::memory_order_release, std::memory_order_acquire>(kRounds);
  int seq_cst = store_buffering<std::memory_order_seq_cst, std::memory_order_seq_cst>(kRounds);
  std::printf("  r1 == r2 == 0 seen: relaxed %d, release/acquire %d, seq_cst %d (of %d)\n", relaxed, acq_rel, seq_cst, kRounds);
  CHECK(seq_cst == 0);  // forbidden by seq_cst; allowed (and observable on x86) for the others

  lab::section("atomic_ref on plain memory (C++20)");
  std::vector<int> hist(4, 0);
  ts.clear();
  for (int t = 0; t < 4; ++t)
    ts.emplace_back([&] { for (int i = 0; i < 10'000; ++i) std::atomic_ref<int>(hist[i % 4]).fetch_add(1, std::memory_order_relaxed); });
  for (auto& t : ts) t.join();
  CHECK(hist[0] == 10'000 && hist[3] == 10'000);

  lab::section("false sharing");
  constexpr int kIters = 5'000'000;
  double same = hammer<SameLine>(kIters), padded = hammer<Padded>(kIters);
  std::printf("  same cache line: %.1f ms, padded: %.1f ms (%.1fx)\n", same, padded, same / padded);
  CHECK(sizeof(Padded) == 2 * kLine);

  return lab::finish();
}
//@ show

//! ## Lab
//!
//! **This page is the lab.** It's generated from [`10-memory-model-and-atomics.cpp`](10-memory-model-and-atomics.cpp), and every code block above is compiled and tested from that file. Its hidden `main()` checks the atomic API, publishes data with relaxed flags plus one acquire fence, pushes 2 M items through the SPSC ring, runs a relaxed counter and the CAS-loop `atomic_max` across 4 threads, protects a counter with the spinlock, runs the store-buffering test 100,000 times per ordering, uses `atomic_ref`, and measures false sharing.
//!
//! ```bash
//! g++ -std=c++23 -O2 -pthread 06-cpp/10-memory-model-and-atomics.cpp -latomic && ./a.out
//! # or with everything else: cd labs && cmake -B build && cmake --build build && ctest --test-dir build -R memory
//! cmake -B build-tsan -DLAB_SANITIZE=thread   # it must stay TSan-clean
//! ```
//!
//! Predict before running:
//! 1. Change the producer's `tail_.store` to `relaxed`. Will the x86 run fail? Will TSan complain?
//! 2. Remove `alignas(64)` from the ring's members. What happens to items/s?
//! 3. In the SB test, make only the stores seq_cst and the loads acquire. Can 0/0 still appear?
//!
//! ## Recall
//! - Q:: Define a data race in C++. ;; A:: Two accesses to the same memory location from different threads, at least one a write and at least one non-atomic, not ordered by happens-before. Undefined behaviour.
//! - Q:: What creates a synchronizes-with edge? ;; A:: A release operation on an atomic and an acquire operation on the same atomic that reads the released value (or a later RMW in its release sequence); also mutex unlock→lock, thread start/join, promise→future.
//! - Q:: What extra guarantee does seq_cst give over acquire/release? ;; A:: A single total order of all seq_cst operations that every thread agrees on; it forbids the store-buffering outcome r1 == r2 == 0.
//! - Q:: Which litmus test needs seq_cst and why? ;; A:: Store buffering (x=1; r1=y ‖ y=1; r2=x): with release/acquire each store can sit in a store buffer while the next load executes, so both loads can read 0.
//! - Q:: How do acquire loads and release stores compile on x86 and on ARMv8? ;; A:: x86: plain mov (TSO). ARMv8: ldar / stlr.
//! - Q:: How does a seq_cst store compile on x86? ;; A:: xchg (or mov + mfence): the store buffer must drain before later loads.
//! - Q:: Is volatile enough for thread synchronisation in C++? ;; A:: No: it prevents compiler elision for MMIO but gives no atomicity or inter-thread ordering.
//! - Q:: compare_exchange_weak vs strong? ;; A:: Weak may fail spuriously (LL/SC hardware) and belongs in a retry loop; strong fails only if the value differed.
//! - Q:: What is the ABA problem? ;; A:: A CAS succeeds because the value changed from A to B and back to A, so a stale assumption (e.g. A's next pointer) is installed. Fix with version tags, hazard pointers, RCU or epochs.
//! - Q:: In an SPSC ring, which orderings are needed and why no CAS? ;; A:: Producer publishes tail with release, consumer reads it with acquire (and the reverse for head). Each index has a single writer, so plain stores suffice.
//! - Q:: What is false sharing and how do you fix it? ;; A:: Threads writing different variables in one cache line make it bounce between cores; align/pad each hot variable to its own line (alignas(64)).
//! - Q:: What does atomic_thread_fence(release) do? ;; A:: Orders all earlier memory operations before later atomic stores, so a later relaxed store acts like a release store for an acquire that reads it.
//! - Q:: Why is shared_ptr's decrement fetch_sub(release) plus an acquire fence before delete? ;; A:: Every thread's last use must happen-before the deletion; the releases form a release sequence that the deleting thread's acquire synchronizes with.
//! - Q:: Two threads write different bit-fields of the same struct. Race? ;; A:: Yes: adjacent bit-fields are one memory location.
//!
//! ## You can now…
//! - [ ] Define a data race and explain why the whole program becomes undefined
//! - [ ] Explain happens-before and synchronizes-with, and spot missing release/acquire pairs
//! - [ ] Choose memory orders for counters, flags, queues, locks and reference counts
//! - [ ] Explain MP, SB and IRIW and which order each needs
//! - [ ] Write CAS loops and explain spurious failure, ABA and progress guarantees
//! - [ ] Map C++ orders to x86, ARM and RISC-V instructions
//! - [ ] Implement an SPSC ring buffer and explain every ordering and padding choice
//! - [ ] Measure and fix false sharing
//!
//! ## References
//! - A. Williams, *C++ Concurrency in Action* (2nd ed.), chapters 5 and 7
//! - H. Boehm, S. Adve, "Foundations of the C++ Concurrency Memory Model", PLDI 2008; P. Sewell et al., "C/C++11 mappings to processors" (Cambridge)
//! - M. Batty et al., "Mathematizing C++ Concurrency", POPL 2011; Preshing on Programming, "Acquire and Release Semantics"
