---
title: "Systems data structures"
tier: core
crash: 1w
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Systems data structures

> **Prereqs:** [linked lists](06-linked-lists.md), [hashing](05-hashing.md), [C++ memory model](../06-cpp/10-memory-model-and-atomics.md) · **Home of:** systems data structures · **Used by:** [systems coding bank](../18-interview/04-systems-coding-bank.md), runtimes and drivers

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

Systems code (runtimes, drivers, compilers, servers) relies on a small set of structures with strict performance properties: constant-time, allocation-free, cache-friendly, sometimes lock-free. Interviews for runtime and infra roles ask you to implement them from scratch, and they appear everywhere in accelerator stacks: command rings, buffer pools, kernel caches.

## Mental model

Tools in a workshop chosen for guarantees rather than generality: a conveyor belt (ring buffer) that never needs new space, a rack of identical bins (memory pool) where you grab and return bins instantly, a "recently used" shelf (LRU cache) where the oldest item falls off the end.

```
 ring buffer (capacity 8, power of two):   [ _ _ x x x x _ _ ]
                                                  ^head   ^tail
 push: buf[tail & 7] = v; tail++      pop: v = buf[head & 7]; head++
 full: tail - head == 8               empty: tail == head
```

**Where the analogy breaks:** lock-free versions add memory-ordering rules that have no physical counterpart.

## Core concepts

### 1. Ring buffer
Fixed array, head and tail indices. With power-of-two capacity and free-running unsigned indices, `index & (cap − 1)` wraps and full/empty are simple to tell apart. **SPSC** (one producer, one consumer) can be lock-free with acquire/release on the indices. Used for device command/completion queues, logging, audio/network pipelines.

### 2. Memory pool (fixed-size allocator)
Pre-allocate N equal blocks; keep a free list threaded through free blocks. Allocate = pop, free = push: O(1), no fragmentation, deterministic. Arena (bump) allocators free everything at once (per-frame, per-request, per-compilation).

### 3. LRU cache
Hash map from key to a node in a doubly linked list ordered by recency. `get`: move node to front. `put`: insert at front, evict tail when over capacity. O(1) operations. Used for compiled-kernel caches, page caches, autotuning result caches.

### 4. Lock-free queue (MPMC)
Michael–Scott queue: CAS on head and tail; requires safe memory reclamation (hazard pointers, epoch-based) and ABA protection. Often a bounded array queue with per-slot sequence numbers (Vyukov) is simpler and faster.

### 5. Bloom filter
Bit array + k hash functions; `add` sets k bits, `query` checks them. No false negatives; false-positive rate ≈ (1 − e^(−kn/m))^k. Used to skip expensive lookups.

### Running example: SPSC ring between a host thread and a submission thread
```cpp
template <class T, size_t N>          // N must be a power of two
class SpscRing {
  std::array<T, N> buf_;
  alignas(64) std::atomic<size_t> head_{0};   // written by consumer
  alignas(64) std::atomic<size_t> tail_{0};   // written by producer
 public:
  bool push(const T& v) {
    size_t t = tail_.load(std::memory_order_relaxed);
    if (t - head_.load(std::memory_order_acquire) == N) return false;   // full
    buf_[t & (N - 1)] = v;
    tail_.store(t + 1, std::memory_order_release);                     // publish
    return true;
  }
  bool pop(T& out) {
    size_t h = head_.load(std::memory_order_relaxed);
    if (h == tail_.load(std::memory_order_acquire)) return false;      // empty
    out = buf_[h & (N - 1)];
    head_.store(h + 1, std::memory_order_release);                     // free the slot
    return true;
  }
};
```

### 🔬 P2: Advanced structures
Slab allocators, per-CPU caches, RCU-protected structures, concurrent hash maps, and skip lists.

## In my work

Prompts:
- Where do ring buffers and pools appear in an NPU runtime or driver (command queues, buffer object pools)?
- What extra steps does a ring shared with a device need beyond the SPSC code above (device-visible memory, cache maintenance, doorbells)?

## Across the industry

| Structure | Where it's used |
|---|---|
| Ring buffer | NVMe/RDMA queues, io_uring, GPU command buffers, audio |
| Pool / arena | game engines, compilers (LLVM BumpPtrAllocator), kernels (slab) |
| LRU cache | kernel/compiled-graph caches, CDNs, databases |
| Bloom filter | databases (LSM trees), networking |

## Gotchas

- **Non-power-of-two rings** with masking.
- **Head and tail in the same cache line** (false sharing).
- **LRU without updating recency on get.**
- **Lock-free code without memory reclamation.**

## Recall
- Q:: Full vs empty in a ring buffer? ;; A:: Keep one slot empty, or track a count; with power-of-two size, use free-running indices and mask.
- Q:: Can a Bloom filter give false negatives? ;; A:: No, only false positives.
- Q:: What problem does hazard-pointer reclamation solve? ;; A:: Freeing a node another thread may still be reading in a lock-free structure.
- Q:: LRU eviction picks which entry? ;; A:: The least recently used, at the tail of the list.
- Q:: Where are ring buffers used in drivers? ;; A:: Command and completion queues shared with devices.

## You can now…
- [ ] Implement a ring buffer, including an SPSC lock-free version.
- [ ] Implement a fixed-size pool and an arena allocator.
- [ ] Implement an O(1) LRU cache.
- [ ] Explain Bloom filters and lock-free queue challenges.

## References
- M. Michael, M. Scott, *Simple, Fast, and Practical Non-Blocking and Blocking Concurrent Queue Algorithms*, PODC 1996.
- D. Vyukov, *Bounded MPMC queue* (1024cores.net).
- A. Williams, *C++ Concurrency in Action*, lock-free data structures chapter.
