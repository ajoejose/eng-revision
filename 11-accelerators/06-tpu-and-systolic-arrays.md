---
title: "TPUs and systolic arrays"
tier: core
crash: 1w
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# TPUs and systolic arrays

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** systolic matrix units, a TPU TensorCore (whole core) vs an NVIDIA Tensor Core (unit inside an SM), VMEM, ICI

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- A **systolic array** is a grid of multiply-accumulate cells where data pulses between neighbours each cycle; each value is reused across a row or column without returning to memory.
- Google's **TPU** builds each **TensorCore** around large **MXUs** (systolic matrix units, 128×128 in many generations), vector and scalar units, and software-managed **VMEM**.
- Careful with names: a **TPU TensorCore** is a whole core; an **NVIDIA Tensor Core** is a matrix unit inside an SM.
- The **XLA** compiler schedules everything statically: tiling, data movement and fusion.
- TPUs scale out with high-speed **ICI** links in 2D/3D tori to form pods.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *How does a systolic array get high reuse?* — Each weight loaded into a cell is used for every activation that flows through it, and partial sums flow to neighbours, so few values go back to memory.
2. *TPU TensorCore vs NVIDIA Tensor Core?* — A TPU TensorCore is a complete core with MXUs, vector units and memory; an NVIDIA Tensor Core is one matrix-multiply unit inside an SM.
3. *Why is the TPU compiler-driven?* — Hardware has simple control and software-managed memory, so XLA must plan tiling, data movement and fusion ahead of time.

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
- Q:: What is an MXU? ;; A:: The TPU's systolic matrix multiply unit.
- Q:: Typical MXU size? ;; A:: 128 × 128 (verify per generation).
- Q:: What compiler targets TPUs? ;; A:: XLA.
- Q:: What is ICI? ;; A:: The TPU inter-chip interconnect.
- Q:: Dataflow of a classic TPU systolic array? ;; A:: Weight-stationary.

## You can now…
- [ ] TODO

## References
TODO
