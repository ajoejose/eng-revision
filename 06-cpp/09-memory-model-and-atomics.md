---
title: "Memory model and atomics"
tier: core
crash: 72h
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Memory model and atomics

> **Prereqs:** [coherence and consistency](../02-computer-architecture/07-coherence-and-consistency.md), [atomics and synchronisation (OS)](../03-os/04-atomics-and-synchronization.md) · **Home of:** the C++ memory model · **Used by:** [concurrency library](10-concurrency-library.md), [systems data structures](../07-dsa/14-system-data-structures.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Two threads accessing the same non-atomic object, at least one writing, without synchronisation is a **data race: undefined behaviour**.
- **happens-before** is built from sequenced-before (within a thread) plus synchronizes-with (across threads). If A happens-before B, B sees A's effects.
- A **release** store paired with an **acquire** load that reads its value creates synchronizes-with: everything before the release is visible after the acquire.
- `seq_cst` (the default) adds one global order of all seq_cst operations; `relaxed` guarantees only atomicity, fine for counters and statistics.
- Hardware differs: on x86 (TSO) acquire loads and release stores are plain moves, and seq_cst stores need `xchg` or `mfence`; on ARMv8 they map to `ldar` / `stlr`.

**Must-know numbers and formulas**
- Cache line = 64 B on most CPUs: separate hot atomics by `alignas(64)` (or `std::hardware_destructive_interference_size`) to avoid false sharing.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Explain acquire and release with an example.* — Producer writes data, then stores flag=true with release. Consumer loads flag with acquire; once it sees true, it's guaranteed to see the data. Release stops earlier writes moving after it; acquire stops later reads moving before it.
2. *When is memory_order_relaxed enough?* — When the atomic itself is the only shared state and you don't use it to publish other data, e.g. an event counter or statistics read at the end.
3. *What is false sharing and how do you fix it?* — Different threads write different variables in the same cache line, so the line ping-pongs between cores. Pad or align each hot variable to its own line.

</details>
<!-- p0:end -->

---

## Why it exists

Compilers and CPUs reorder memory operations for speed. In single-threaded code that's invisible, but between threads it changes what each thread can observe. The C++ memory model defines exactly which reorderings are allowed and gives atomics with orderings so you can write correct lock-free code, ring buffers shared with devices, and fast synchronisation. It's a classic deep-dive interview topic.

## Mental model

Postal mail between offices. Within one office, letters are written in order, but the postal service may deliver them out of order unless you mark one as "deliver after everything I sent before" (release) and the recipient agrees to "open nothing until this one arrives" (acquire). Sequential consistency is a single global post office where everyone agrees on one order for all marked letters.

```cpp
std::atomic<bool> ready{false};
int data = 0;

// producer                               // consumer
data = 42;                                while (!ready.load(std::memory_order_acquire)) {}
ready.store(true, std::memory_order_release);   assert(data == 42);   // guaranteed
```

**Where the analogy breaks:** relaxed atomics are like letters with no ordering promises at all, but each individual letter still arrives intact (atomicity).

## Core concepts

### 1. Data races
Two accesses to the same memory location from different threads, at least one a write, not both atomic, and not ordered by happens-before: **undefined behaviour**. Not "a stale value": the whole program's behaviour is undefined.

### 2. Happens-before
Built from sequenced-before (program order within a thread) and synchronizes-with (a release operation and an acquire operation that reads its value, or mutex unlock/lock, thread start/join). If A happens-before B, B sees A's effects.

### 3. Memory orders
| Order | Guarantees | Typical use |
|---|---|---|
| `relaxed` | atomicity only | counters, statistics |
| `acquire` (loads) | later reads/writes can't move before it | consuming published data |
| `release` (stores) | earlier reads/writes can't move after it | publishing data |
| `acq_rel` | both (read-modify-write) | lock-free updates |
| `seq_cst` (default) | acquire/release + one total order of all seq_cst ops | simplest correct choice |

### 4. Fences and read-modify-write operations
`std::atomic_thread_fence` orders surrounding relaxed operations. RMW operations (`fetch_add`, `exchange`, `compare_exchange_weak/strong`) are atomic; CAS loops implement lock-free algorithms.

### 5. Mapping to hardware
x86 (TSO): acquire loads and release stores are plain moves; seq_cst stores need `xchg` or `mfence`. ARMv8: `ldar`/`stlr` for acquire/release; `dmb` barriers for fences. RISC-V: fence instructions or `.aq`/`.rl` bits. That's why code that "works on x86" can fail on ARM.

### 6. False sharing
Atomics (or any hot variables) written by different threads in one cache line make the line bounce between cores. Align to 64 bytes or `std::hardware_destructive_interference_size`.

### Running example: SPSC ring buffer between a host thread and a device-polling thread
The producer writes the slot, then stores `tail` with release; the consumer loads `tail` with acquire, reads the slot, then stores `head` with release; the producer loads `head` with acquire to check for space. Each index is written by one side only, so no CAS is needed. (Real device rings also need DMA cache maintenance and device-visible memory.)

### 🔬 P2: The hard parts
Release sequences, why `memory_order_consume` failed in practice, out-of-thin-air values, mixing seq_cst with weaker orders and fences, and the litmus tests (message passing, store buffering, IRIW) that distinguish models.

## In my work

Prompts:
- How do host-side runtime structures (command queues, completion rings) use acquire/release with memory shared with a device?
- Why does device-shared memory need more than C++ atomics (cache coherence, DMA ordering, MMIO)?

## Across the industry

| Language | Model |
|---|---|
| C++ / C | C++11 memory model (atomics with orders) |
| Rust | same orders as C++ (Ordering enum) |
| Java | JMM: volatile ≈ seq_cst, final-field semantics |
| CUDA | PTX memory model with scopes (cta, gpu, sys) |

## Gotchas

- **Using `volatile` for synchronisation** (it isn't).
- **Relaxed loads to check a flag** that publishes data.
- **Testing on x86 only:** reordering bugs appear on ARM.
- **Atomics in the same cache line** written by different threads.

## Recall
- Q:: Define a data race in C++. ;; A:: Two conflicting accesses (at least one write) to the same memory location from different threads, not both atomic and not ordered by happens-before. It is undefined behaviour.
- Q:: What extra guarantee does seq_cst give over acquire/release? ;; A:: A single total order of all seq_cst operations that every thread agrees on.
- Q:: Is `volatile` enough for thread synchronisation in C++? ;; A:: No. volatile prevents some compiler optimisations for memory-mapped I/O but gives no atomicity or inter-thread ordering.
- Q:: How does a seq_cst store compile on x86? ;; A:: As `xchg` (or `mov` + `mfence`); acquire loads and release stores are plain `mov`s because x86 is TSO.
- Q:: What does an atomic_thread_fence(release) do? ;; A:: It orders all earlier memory operations before any later atomic store, so a later relaxed store can act like a release store.
- Q:: What is compare_exchange_weak and why loop it? ;; A:: Atomically replace the value if it equals `expected`; the weak form may fail spuriously (LL/SC hardware), so it's used in a retry loop.

## You can now…
- [ ] Define a data race and explain why it's undefined behaviour.
- [ ] Explain happens-before and release/acquire synchronisation with an example.
- [ ] Choose memory orders for counters, flags and lock-free structures.
- [ ] Explain how C++ orders map to x86 and ARM instructions.

## References
- A. Williams, *C++ Concurrency in Action* (2nd ed.), chapter 5.
- H. Boehm, S. Adve, *Foundations of the C++ Concurrency Memory Model*, PLDI 2008.
- cppreference.com: std::memory_order; P. Sewell et al., C/C++11 mappings to processors (Cambridge).
