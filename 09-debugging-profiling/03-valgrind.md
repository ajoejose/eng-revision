---
title: "Valgrind"
tier: brief
crash: none
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Valgrind

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** memcheck, callgrind, cachegrind, massif

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Valgrind runs programs on a synthetic CPU, so it needs no recompilation but is slow (10–50×).
- **memcheck**: invalid reads and writes, uninitialised use, leaks.
- **callgrind**: instruction-level call-graph profiling (view with KCachegrind).
- **cachegrind**: simulated cache and branch behaviour per line.
- **massif**: heap usage over time. Sanitizers are faster for most memory bugs today.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Valgrind memcheck vs ASan?* — memcheck needs no rebuild but is far slower; ASan needs recompilation, runs much faster and catches stack and global overflows better.
2. *What does massif show?* — Heap memory usage over time and which call sites allocate it.
3. *When is callgrind useful?* — Deterministic, instruction-count call graphs to find hot functions without sampling noise.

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
- Q:: Run memcheck with leak details? ;; A:: valgrind --leak-check=full ./prog.
- Q:: Tool to view callgrind output? ;; A:: KCachegrind.
- Q:: Why is Valgrind slow? ;; A:: It translates and instruments every instruction at runtime.
- Q:: What does cachegrind simulate? ;; A:: Cache and branch-predictor behaviour.
- Q:: Need to recompile for Valgrind? ;; A:: No, though -g helps.

## You can now…
- [ ] TODO

## References
TODO
