---
title: "CPU parallelism"
tier: brief
crash: 4w
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# CPU parallelism

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** threads, OpenMP, intrinsics, thread pools

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Combine **threads** across cores with **SIMD** within each core for full CPU throughput.
- **OpenMP** parallelises loops with pragmas (`#pragma omp parallel for`, `reduction`, `schedule`); **thread pools** (or TBB) for task parallelism.
- Intrinsics (`_mm256_fmadd_ps`, NEON `vfmaq_f32`) when the compiler won't vectorise.
- Watch for false sharing, load imbalance, NUMA placement and memory bandwidth saturation.
- Bandwidth-bound loops stop scaling once memory bandwidth is saturated, often well before all cores are used.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Why does a memory-bound loop stop scaling with more threads?* — All threads share the memory bandwidth; once it's saturated, extra cores only wait.
2. *What does schedule(dynamic) do in OpenMP?* — Hands out loop chunks on demand, balancing uneven iteration costs at some scheduling overhead.
3. *How do you avoid false sharing in per-thread counters?* — Pad each counter to its own cache line, or accumulate locally and combine at the end.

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
- Q:: OpenMP pragma for a parallel sum? ;; A:: #pragma omp parallel for reduction(+:sum).
- Q:: What is TBB? ;; A:: Intel's Threading Building Blocks, a task-parallel C++ library.
- Q:: Why pin OpenMP threads? ;; A:: Stable placement, cache locality and NUMA locality.
- Q:: Intrinsic family for AVX2 FMA? ;; A:: _mm256_fmadd_ps.
- Q:: Load imbalance fix? ;; A:: Dynamic or guided scheduling, or finer-grained tasks.

## You can now…
- [ ] TODO

## References
TODO
