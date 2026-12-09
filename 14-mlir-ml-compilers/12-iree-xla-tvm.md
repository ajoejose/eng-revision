---
title: "IREE, XLA and TVM"
tier: brief
crash: 4w
roles: [compiler]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# IREE, XLA and TVM

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** IREE, OpenXLA/StableHLO and sharding, TVM Relax/TensorIR/MetaSchedule

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- **IREE**: an MLIR-based end-to-end compiler and runtime (StableHLO/TOSA/torch → executables for CPU, GPU, Vulkan and accelerators), with **dispatch regions**, data tiling and microkernels.
- **OpenXLA/XLA**: compiles StableHLO/HLO for TPUs, GPUs and CPUs; fusion-heavy; sharding is moving from **GSPMD** to **Shardy**, an MLIR-based partitioner that JAX now uses by default.
- **TVM**: Relax (graph IR) + TensorIR (loop-level IR) with automatic scheduling (MetaSchedule); the legacy Relay, AutoTVM and Ansor components have been phased out in favour of this flow.
- Common themes: graph capture → fusion into kernels → tiling/scheduling per target → runtime.
- Differences: how much is search vs heuristics, runtime design, and how hardware back ends plug in.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Compare IREE, XLA and TVM in one line each.* — IREE: MLIR-native compiler plus a lightweight runtime for many targets. XLA: production compiler for TPUs and GPUs with strong fusion and sharding. TVM: tensor compiler with schedule search, popular for diverse edge hardware.
2. *What is a dispatch region in IREE?* — A group of fused ops compiled into one executable kernel, scheduled by the runtime.
3. *What does GSPMD do?* — Partitions a single-device program across many devices from sharding annotations, inserting the needed collectives.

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
- Q:: Input dialects for IREE? ;; A:: StableHLO, TOSA, torch (via torch-mlir).
- Q:: XLA's primary hardware? ;; A:: TPUs (and GPUs).
- Q:: TVM's loop-level IR? ;; A:: TensorIR.
- Q:: TVM's auto-scheduler? ;; A:: MetaSchedule.
- Q:: XLA's sharding approach? ;; A:: Shardy (MLIR-based, replacing GSPMD), driven by sharding annotations.

## You can now…
- [ ] TODO

## References
TODO
