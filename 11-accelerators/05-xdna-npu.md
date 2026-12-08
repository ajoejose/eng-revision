---
title: "The XDNA NPU"
tier: core
crash: 1w
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# The XDNA NPU

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** XDNA/XDNA2 in client SoCs, spatial vs temporal partitioning, runtime stack (public sources only)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- **XDNA** is AMD's client NPU (Ryzen AI), built from an **AI Engine array** (AIE-ML generation) inside the laptop SoC; **XDNA2** is the larger, faster follow-on (marketed at up to ~50 TOPS int8, verify).
- It shares system memory with CPU and GPU; data reaches the array through shim DMAs, memory tiles and compute tiles.
- The array can be **partitioned spatially** (column groups for different workloads) and **time-multiplexed** between contexts.
- Software stack (public): Linux **amdxdna** driver, **XRT** runtime, the open **mlir-aie / IRON** toolchain, and ONNX Runtime with the Vitis AI execution provider for models (verify current names).
- Its strength is sustained, efficient inference (vision, speech, small LLMs) on battery; bandwidth to shared LPDDR limits large models.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *How does XDNA differ from a discrete GPU?* — It's a spatial dataflow array of VLIW tiles on the laptop SoC sharing LPDDR, optimised for performance per watt, with compile-time mapping instead of runtime warp scheduling.
2. *What limits LLM decode speed on a laptop NPU?* — Shared memory bandwidth: every token streams the weights from LPDDR, so tokens/s ≈ bandwidth ÷ weight bytes.
3. *What is spatial partitioning on XDNA?* — Assigning groups of array columns to different workloads or contexts so they run concurrently.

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
- Q:: Which AIE generation does XDNA use? ;; A:: AIE-ML (AIE2); XDNA2 an enhanced version (verify).
- Q:: Linux driver for XDNA? ;; A:: amdxdna.
- Q:: Runtime used by the host? ;; A:: XRT.
- Q:: Open-source programming toolchain? ;; A:: mlir-aie with IRON.
- Q:: Memory the NPU uses for weights? ;; A:: Shared system memory (LPDDR), staged through on-chip memory tiles.

## You can now…
- [ ] TODO

## References
TODO
