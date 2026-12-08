---
title: "Systems data structures"
tier: core
crash: 1w
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Systems data structures

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** ring buffer, LRU cache, memory pool, lock-free queue, bloom filter

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- **Ring buffer**: fixed array with head/tail indices; O(1) push/pop, no allocation; single-producer/single-consumer versions can be lock-free.
- **LRU cache**: hash map from key to a node in a doubly linked list ordered by recency; get and put in O(1).
- **Memory pool**: pre-allocate fixed-size blocks and keep a free list; O(1) allocate and free, no fragmentation.
- **Lock-free queue** (Michael–Scott): CAS on head and tail pointers; needs safe memory reclamation (hazard pointers, epochs).
- **Bloom filter**: k hash functions set bits in an array; answers 'definitely not' or 'maybe', with tunable false positives.

**Must-know numbers and formulas**
- Bloom filter false-positive rate ≈ (1 − e^(−kn/m))^k; optimal k ≈ (m/n)·ln 2.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Design an LRU cache with O(1) operations.* — A hash map from key to a list node, plus a doubly linked list with the most recent at the front; on get, move the node to the front; on put, insert at the front and evict from the back when full.
2. *How does an SPSC ring buffer avoid locks?* — Only the producer writes the tail and only the consumer writes the head; with acquire/release atomics on those indices, each side sees the other's progress safely.
3. *Why use a memory pool in real-time or kernel code?* — Allocation is O(1) and deterministic, with no fragmentation and no system calls.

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
- Q:: Full vs empty in a ring buffer? ;; A:: Keep one slot empty, or track a count; with power-of-two size, use free-running indices and mask.
- Q:: Can a Bloom filter give false negatives? ;; A:: No, only false positives.
- Q:: What problem does hazard-pointer reclamation solve? ;; A:: Freeing a node another thread may still be reading in a lock-free structure.
- Q:: LRU eviction picks which entry? ;; A:: The least recently used, at the tail of the list.
- Q:: Where are ring buffers used in drivers? ;; A:: Command and completion queues shared with devices.

## You can now…
- [ ] TODO

## References
TODO
