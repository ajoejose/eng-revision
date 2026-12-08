---
title: "Why accelerators"
tier: brief
crash: 1w
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Why accelerators

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** efficiency, data reuse, specialisation, what CPUs waste

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- General-purpose CPUs spend most energy on instruction fetch, decode, scheduling and caches, not on arithmetic.
- ML workloads are dense, regular linear algebra with lots of **data reuse**, so specialised hardware can do the same math with far less overhead.
- Accelerators win by: many simple compute units, **matrix units**, **software-managed on-chip memory**, low-precision data types, and dataflow that keeps data close.
- The cost: less flexibility, and a heavy burden on compilers and kernel writers to map workloads well.
- Spectrum: CPU → GPU (programmable, throughput) → NPU/TPU (specialised dataflow) → fixed-function ASIC.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Why are accelerators more energy efficient than CPUs for ML?* — They cut per-operation overhead (control, caches, speculation) and data movement, using wide matrix units, local SRAM and narrow types.
2. *What's the main trade-off of an NPU vs a GPU?* — Better performance per watt on supported operations, but less flexibility and a less mature software stack, so new operators and models are harder to support.
3. *Why does the compiler matter more for accelerators?* — With no caches or out-of-order hardware to hide mistakes, tiling, data movement and scheduling decided at compile time determine performance.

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
- Q:: Where does most CPU energy go? ;; A:: Control overhead and data movement rather than arithmetic.
- Q:: Three key accelerator features? ;; A:: Matrix units, software-managed on-chip memory, low-precision types.
- Q:: What property of ML workloads helps accelerators? ;; A:: Regular, dense computation with high data reuse.
- Q:: Spectrum from flexible to specialised? ;; A:: CPU, GPU, NPU/TPU, fixed-function ASIC.
- Q:: Main software burden of accelerators? ;; A:: Mapping and scheduling work and data movement efficiently.

## You can now…
- [ ] TODO

## References
TODO
