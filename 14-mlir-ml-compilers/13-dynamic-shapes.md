---
title: "Dynamic shapes"
tier: brief
crash: 4w
roles: [compiler]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Dynamic shapes

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** symbolic shapes, bucketing, recompilation

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Real workloads have varying sizes (batch, sequence length); compilers represent them as **symbolic** dimensions (`?` in MLIR, SymInt in PyTorch).
- Strategies: compile one generic kernel with runtime sizes, **specialise** and cache per shape, or **bucket** shapes (pad to a few sizes).
- Dynamic shapes complicate tiling (remainders), memory planning and fusion decisions.
- Too much specialisation causes recompilation storms; too little loses performance.
- Shape constraints and relations (e.g. seq_len divisible by 64) help compilers generate fast code safely.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Bucketing vs fully dynamic kernels?* — Bucketing pads to a few fixed sizes for fast specialised kernels at the cost of wasted work; dynamic kernels handle any size with some overhead for bounds and remainders.
2. *Why do dynamic shapes hurt accelerators?* — Static mapping, buffer allocation and tiling are planned at compile time; unknown sizes force conservative choices or recompilation.
3. *How does PyTorch avoid recompiling for every new length?* — It marks dimensions dynamic (symbolic) after seeing variation, compiling one kernel valid for a range with guards.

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
- Q:: MLIR notation for a dynamic dimension? ;; A:: ? in the tensor type.
- Q:: What is shape bucketing? ;; A:: Rounding sizes up to a few predefined values.
- Q:: Cost of over-specialisation? ;; A:: Many recompilations and cache entries.
- Q:: What is a remainder loop? ;; A:: Extra code for the leftover iterations when a size isn't a multiple of the tile.
- Q:: PyTorch's symbolic integer type? ;; A:: SymInt.

## You can now…
- [ ] TODO

## References
TODO
