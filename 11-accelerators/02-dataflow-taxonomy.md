---
title: "Dataflow taxonomy"
tier: core
crash: 1w
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Dataflow taxonomy

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** weight-, output- and row-stationary, spatial vs temporal architectures

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- A **dataflow** says which operand stays put in a processing element while others stream past, to maximise reuse.
- **Weight-stationary**: weights stay in PEs, activations stream (TPU-style systolic arrays). **Output-stationary**: partial sums stay until complete. **Input-stationary**: inputs stay.
- **Row-stationary** (Eyeriss) balances reuse of all three for convolutions.
- **Spatial** architectures map different operations to different units with data flowing between them (AIE graphs, Cerebras); **temporal** ones time-multiplex the same units (GPUs).
- The best dataflow depends on layer shapes; mapping-space search and cost models (Timeloop, MAESTRO) choose it.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Weight- vs output-stationary?* — Weight-stationary keeps weights in each PE and streams inputs, reusing weights; output-stationary accumulates each output in place, avoiding partial-sum traffic.
2. *Spatial vs temporal architecture?* — Spatial: computation is laid out across hardware with data streaming between units. Temporal: the same units run different work over time with data going through shared memory.
3. *Why does dataflow choice matter?* — It decides which data is reused locally and which moves, and data movement dominates energy and often time.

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
- Q:: Which dataflow do TPU systolic arrays use? ;; A:: Weight-stationary.
- Q:: What is a PE? ;; A:: A processing element: one compute unit in an array.
- Q:: What did Eyeriss introduce? ;; A:: The row-stationary dataflow.
- Q:: Name a cost-model tool for mappings. ;; A:: Timeloop (or MAESTRO).
- Q:: Is the AIE array spatial or temporal? ;; A:: Spatial: kernels are placed on tiles and data streams between them.

## You can now…
- [ ] TODO

## References
TODO
