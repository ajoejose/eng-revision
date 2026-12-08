---
title: "Memory model and atomics"
tier: core
crash: 72h
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Memory model and atomics

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** happens-before, memory orderings, fences, false sharing, mapping to hardware (links 02/07)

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
- Q:: Define a data race in C++. ;; A:: Two conflicting accesses (at least one write) to the same memory location from different threads, not both atomic and not ordered by happens-before. It is undefined behaviour.
- Q:: What extra guarantee does seq_cst give over acquire/release? ;; A:: A single total order of all seq_cst operations that every thread agrees on.
- Q:: Is `volatile` enough for thread synchronisation in C++? ;; A:: No. volatile prevents some compiler optimisations for memory-mapped I/O but gives no atomicity or inter-thread ordering.
- Q:: How does a seq_cst store compile on x86? ;; A:: As `xchg` (or `mov` + `mfence`); acquire loads and release stores are plain `mov`s because x86 is TSO.
- Q:: What does an atomic_thread_fence(release) do? ;; A:: It orders all earlier memory operations before any later atomic store, so a later relaxed store can act like a release store.
- Q:: What is compare_exchange_weak and why loop it? ;; A:: Atomically replace the value if it equals `expected`; the weak form may fail spuriously (LL/SC hardware), so it's used in a retry loop.

## You can now…
- [ ] TODO

## References
TODO
