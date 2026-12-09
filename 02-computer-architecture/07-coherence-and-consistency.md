---
title: "Coherence and memory consistency"
tier: core
crash: 4w
roles: [kernel, runtime]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Coherence and memory consistency

> **Prereqs:** [caches](05-caches.md) · **Home of:** hardware cache coherence and memory consistency · **Used by:** [C++ memory model](../06-cpp/09-memory-model-and-atomics.md), [atomics and synchronisation](../03-os/04-atomics-and-synchronization.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- **Coherence**: all cores agree on the order of writes to a single address. **Consistency**: what orders of accesses to different addresses other cores may observe.
- **MESI** (Modified, Exclusive, Shared, Invalid) tracks each line's state; a write needs exclusive ownership, invalidating other copies.
- Store buffers let a core continue before its store is visible, which is why weaker orderings exist.
- **x86-TSO** only reorders a store with a later load; **ARMv8** and **RISC-V (RVWMO)** allow more reordering, so code needs fences or acquire/release instructions.
- Litmus tests (message passing, store buffering) define what each model allows; C++ atomics map onto them.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Coherence vs consistency?* — Coherence is per address (one write order everyone agrees on); consistency covers ordering across different addresses.
2. *What reordering does x86 allow?* — A store followed by a load to a different address may be reordered (store buffer); everything else stays in order.
3. *Why does message passing need fences on ARM but not on x86?* — ARM may reorder the data store after the flag store (or the loads), so you need release/acquire (stlr/ldar); x86 TSO keeps store-store and load-load order.

</details>
<!-- p0:end -->

---

## Why it exists

With several cores each holding cached copies of memory, two questions arise. Coherence: do all cores agree on the value of one location? Consistency: in what order can other cores observe writes to different locations? The answers decide how fast multithreaded code runs (cache-line ping-pong) and whether lock-free code is correct, especially on ARM and RISC-V, which allow more reordering than x86.

## Mental model

Coherence is a shared notebook where only one person may write on a page at a time, and everyone else's copy of that page is torn out when someone writes. Consistency is about whether people see pages updated in the order they were written; some offices (x86) almost always deliver updates in order, others (ARM) only when you ask explicitly.

```
 Message passing litmus test
   Core 0: data = 1; flag = 1;          Core 1: r1 = flag; r2 = data;
   Can Core 1 see r1 = 1 and r2 = 0?
     x86-TSO:  no  (store→store and load→load order kept)
     ARMv8:    yes, unless release/acquire (stlr/ldar) or barriers are used
```

**Where the analogy breaks:** store buffers mean a core can even read its own write before others can see it, which is why store→load reordering is allowed even on x86.

## Core concepts

### 1. Cache coherence protocols
**MESI** states per line: Modified (dirty, exclusive), Exclusive (clean, only copy), Shared (clean, maybe several copies), Invalid. Writing requires exclusive ownership: other copies are invalidated. Variants: MOESI (Owned state shares dirty data), MESIF. Implemented by snooping (small systems) or directories (large systems, ARM CHI).

### 2. Cost of sharing
A line written by several cores bounces between caches (tens to hundreds of cycles each time). **False sharing**: different variables in the same line cause the same bouncing.

### 3. Store buffers and why reordering happens
Cores put stores in a buffer and continue; other cores see them later. Loads can bypass buffered stores to other addresses. Invalidation queues and out-of-order loads add further reorderings on weaker models.

### 4. Consistency models
- **Sequential consistency:** one global order consistent with each thread's program order (simple, slow to implement).
- **x86-TSO:** only store→load to different addresses may reorder.
- **ARMv8 (other-multi-copy-atomic) and RISC-V RVWMO:** loads and stores may reorder unless ordered by dependencies, acquire/release instructions or barriers.

### 5. Fences and ordered instructions
x86: `mfence`, locked instructions (`xchg`, `lock add`). ARMv8: `dmb`, `dsb`, `ldar`/`stlr`. RISC-V: `fence`, `.aq`/`.rl`. C++ atomics map onto these ([memory model](../06-cpp/09-memory-model-and-atomics.md)).

### Running example
A host thread fills a command buffer, then writes a "ready" index read by a runtime thread on another core. On x86 a plain store order happens to work (but is still a C++ data race without atomics); on ARM the runtime may see the new index before the commands. Release/acquire atomics fix it on both.

### 🔬 P2: Deeper models
Multi-copy atomicity, IRIW litmus tests, formal models (herd7, axiomatic models), coherence for accelerators (CXL.cache, ACE/CHI), and GPU memory models with scopes.

## In my work

Prompts:
- Is the AIE array cache-coherent with the host? What replaces coherence (explicit DMA, cache maintenance, locks)?
- How do host-side drivers order writes to device-shared memory before ringing a doorbell?

## Across the industry

| Architecture | Model | Notes |
|---|---|---|
| x86-64 | TSO | strong; seq_cst stores need fences |
| ARMv8 | weak, other-multi-copy-atomic | acquire/release instructions |
| RISC-V | RVWMO (optional TSO extension) | fences, .aq/.rl |
| NVIDIA PTX | scoped weak model | fences with cta/gpu/sys scope |

## Gotchas

- **Testing concurrency only on x86.**
- **Confusing coherence with consistency.**
- **Assuming device memory is coherent** with CPU caches.

## Recall
- Q:: What does MESI stand for? ;; A:: Modified, Exclusive, Shared, Invalid.
- Q:: Why does false sharing hurt? ;; A:: Writes from different cores to one line force it to bounce between caches.
- Q:: What is a store buffer? ;; A:: A queue holding a core's stores until they're written to cache, letting later loads proceed.
- Q:: Which models are weaker than TSO? ;; A:: ARMv8 and RISC-V RVWMO.
- Q:: How does C++ seq_cst store map on x86? ;; A:: xchg (or mov + mfence).
- Q:: What is a litmus test? ;; A:: A tiny multi-threaded program used to show which outcomes a memory model allows.

## You can now…
- [ ] Explain MESI and the cost of shared and falsely shared lines.
- [ ] Explain coherence vs consistency.
- [ ] Explain store buffers and the reorderings x86, ARM and RISC-V allow.
- [ ] Analyse the message-passing litmus test.

## References
- D. Sorin, M. Hill, D. Wood, *A Primer on Memory Consistency and Cache Coherence* (2nd ed.).
- P. Sewell et al., *x86-TSO: A Rigorous and Usable Programmer's Model*, CACM 2010.
- Arm Architecture Reference Manual: memory model; RISC-V ISA manual: RVWMO.
