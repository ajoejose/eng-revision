---
title: "Coherence and memory consistency"
tier: core
crash: 4w
roles: [kernel, runtime]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Coherence and memory consistency

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** MESI/MOESI, directories, store buffers, x86-TSO vs ARMv8 vs RISC-V RVWMO, litmus tests, fences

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
- Q:: What does MESI stand for? ;; A:: Modified, Exclusive, Shared, Invalid.
- Q:: Why does false sharing hurt? ;; A:: Writes from different cores to one line force it to bounce between caches.
- Q:: What is a store buffer? ;; A:: A queue holding a core's stores until they're written to cache, letting later loads proceed.
- Q:: Which models are weaker than TSO? ;; A:: ARMv8 and RISC-V RVWMO.
- Q:: How does C++ seq_cst store map on x86? ;; A:: xchg (or mov + mfence).
- Q:: What is a litmus test? ;; A:: A tiny multi-threaded program used to show which outcomes a memory model allows.

## You can now…
- [ ] TODO

## References
TODO
