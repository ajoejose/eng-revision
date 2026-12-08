---
title: "ILP, out-of-order and VLIW"
tier: core
crash: 1w
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# ILP, out-of-order and VLIW

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** superscalar, register renaming, reorder buffer, OoO vs VLIW (compiler does the scheduling — AIE), SMT

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- **Instruction-level parallelism (ILP)**: executing independent instructions at the same time.
- **Superscalar out-of-order (OoO)** CPUs find ILP in hardware: rename registers to remove false dependences, issue ready instructions from a window, retire in order via the reorder buffer.
- **VLIW** puts ILP discovery on the **compiler**: each long instruction bundles several operations into fixed slots. Simpler hardware, but performance depends on scheduling. The AI Engine is VLIW.
- **SMT** (hyper-threading) shares one core between threads to fill idle slots.
- Dependence chains limit ILP: accumulate into several independent registers to break them.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *OoO vs VLIW in one sentence each?* — OoO: hardware dynamically reorders instructions at runtime. VLIW: the compiler statically packs independent operations into bundles.
2. *Why does a reduction loop with one accumulator run slowly?* — Each add depends on the previous, so latency (e.g. 4 cycles) limits throughput; use several accumulators to expose ILP.
3. *Why do accelerators like AIE choose VLIW?* — Predictable workloads let the compiler schedule well, and dropping OoO hardware saves area and power for more compute.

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
- Q:: What does register renaming remove? ;; A:: False dependences (write-after-read and write-after-write).
- Q:: What is a reorder buffer for? ;; A:: Retiring instructions in program order so exceptions are precise.
- Q:: Who schedules instructions on a VLIW machine? ;; A:: The compiler.
- Q:: What is SMT? ;; A:: Simultaneous multithreading: several hardware threads share one core's execution resources.
- Q:: How do you expose ILP in a sum? ;; A:: Use multiple independent accumulators and combine at the end.

## You can now…
- [ ] TODO

## References
TODO
