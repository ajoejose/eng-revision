---
title: "Getting hardware access"
tier: brief
crash: none
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Getting hardware access

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** cloud and Colab GPUs, Ryzen AI machines, simulators, rough costs

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- CUDA and Triton practice needs an NVIDIA GPU: **Google Colab** (free or paid tiers), cloud spot instances, or a consumer card.
- Pick architectures that match what you're learning: Ampere or newer for cp.async and BF16; Hopper for TMA and wgmma.
- AMD GPUs: ROCm on supported Instinct and Radeon cards, or cloud instances.
- AIE / XDNA: a **Ryzen AI** laptop runs the public mlir-aie flow; Versal boards (VCK190, VEK280) for embedded AIE; simulators where available.
- Keep costs down: stop instances when idle, use spot pricing, and develop on CPU first.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Cheapest way to practise CUDA?* — Colab or a cloud spot instance by the hour; a modest consumer GPU if you'll practise a lot.
2. *What do you need for Hopper-specific features?* — An H100 or newer, usually rented in the cloud.
3. *How can you try AIE programming without a Versal board?* — A Ryzen AI (XDNA) laptop with the public mlir-aie / IRON flow (check supported devices).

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
- Q:: Minimum NVIDIA architecture for BF16 tensor cores? ;; A:: Ampere.
- Q:: Hopper-only features to practise? ;; A:: TMA, wgmma, thread-block clusters.
- Q:: How do you avoid surprise cloud bills? ;; A:: Stop or delete instances when idle and set budget alerts.
- Q:: AMD's GPU software stack? ;; A:: ROCm (HIP).
- Q:: Which consumer devices have an XDNA NPU? ;; A:: Ryzen AI laptops.

## You can now…
- [ ] TODO

## References
TODO
