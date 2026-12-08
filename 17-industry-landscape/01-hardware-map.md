---
title: "Hardware map"
tier: brief
crash: 1w
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Hardware map

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** datacenter GPUs, TPUs and ASICs; client and edge NPUs (Hexagon, Apple ANE, Intel NPU, XDNA); startups

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Datacenter GPUs: **NVIDIA** (Hopper H100/H200, Blackwell B200/GB200), **AMD Instinct** (MI300X/MI325X/MI355X, verify).
- Custom accelerators: **Google TPU**, **AWS Trainium/Inferentia**, Microsoft Maia, Meta MTIA.
- Startups: **Cerebras** (wafer-scale), **Groq** (deterministic LPU), **Tenstorrent** (RISC-V + Tensix cores), SambaNova, and others.
- Client and edge NPUs: **AMD XDNA** (Ryzen AI), **Intel NPU** (Core Ultra), **Qualcomm Hexagon**, **Apple Neural Engine**.
- Status changes fast: check dates before quoting any of this (Last verified: not yet).

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Name three custom datacenter AI chips besides GPUs.* — Google TPU, AWS Trainium, Meta MTIA (also Microsoft Maia).
2. *Which client NPUs compete with XDNA?* — Intel's NPU in Core Ultra, Qualcomm's Hexagon NPU in Snapdragon X, Apple's Neural Engine.
3. *What's distinctive about Cerebras and Groq?* — Cerebras uses a wafer-scale chip with huge on-chip memory; Groq uses a deterministic, compiler-scheduled architecture with on-chip SRAM.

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
- Q:: NVIDIA's generation after Hopper? ;; A:: Blackwell.
- Q:: AMD's datacenter GPU line? ;; A:: Instinct (MI300 series and later).
- Q:: Tenstorrent's core design? ;; A:: Tensix cores with RISC-V control.
- Q:: Apple's NPU name? ;; A:: Neural Engine.
- Q:: Qualcomm's NPU? ;; A:: Hexagon.

## You can now…
- [ ] TODO

## References
TODO
