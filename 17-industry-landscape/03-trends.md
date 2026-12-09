---
title: "Trends"
tier: brief
crash: 4w
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Trends

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** low-precision formats, kernel DSLs, MLIR adoption, chiplets, edge inference, where XDNA fits

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- **Lower precision**: FP8 is standard for training and inference; FP4/MX block-scaled formats are arriving.
- **Kernel DSLs**: Triton, CuTe DSL, TileLang, Mojo, ThunderKittens: higher-level ways to write near-peak kernels (these move quickly; check each project's current release).
- **MLIR adoption** across vendors for multi-level compilation and new hardware.
- **Inference dominates**: LLM serving optimisations (batching, KV management, speculative decoding, disaggregation) and on-device AI on NPUs.
- **Scale**: chiplets, rack-scale systems (NVL72-class), and communication-compute overlap. XDNA sits in the on-device segment, competing on performance per watt.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Why is inference the growth area?* — Models are trained once but served to many users continuously, so serving cost dominates spending and drives hardware and software work.
2. *What's driving new kernel DSLs?* — Hand-written CUDA is slow to develop; DSLs aim for near-peak performance with less effort and more portability across new hardware features.
3. *Where does XDNA fit?* — On-device AI in laptops: efficient sustained inference within a battery power budget, alongside CPU and GPU.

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
- Q:: Precision trend after FP8? ;; A:: FP4 and MX block-scaled formats.
- Q:: Name two kernel DSLs besides Triton. ;; A:: CuTe DSL, TileLang (also Mojo, ThunderKittens).
- Q:: What is rack-scale computing? ;; A:: Treating a rack of tightly linked accelerators as one large system.
- Q:: Main metric for client NPUs? ;; A:: Performance per watt.
- Q:: Why chiplets? ;; A:: Yield, cost and mixing process nodes.

## You can now…
- [ ] TODO

## References
TODO
