---
title: "Sparsity and mixture of experts"
tier: brief
crash: 4w
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Sparsity and mixture of experts

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** structured vs unstructured sparsity, MoE routing, expert parallelism

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- **Unstructured** sparsity (any zeros) is hard to speed up on hardware; **structured** sparsity (e.g. 2:4 — 2 non-zeros per 4) is supported by tensor cores for ~2× math.
- **Mixture of experts (MoE)**: a router sends each token to k of many expert FFNs, so parameters grow without proportional compute.
- MoE costs: all experts' weights must be stored and loaded; load balancing matters; **expert parallelism** spreads experts across devices with all-to-all communication.
- Activation sparsity (e.g. after ReLU) can be exploited in some kernels and accelerators.
- Sparsity helps only if the kernel or hardware skips the work and the indexing overhead is small.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Why doesn't unstructured sparsity usually speed things up?* — Irregular zeros need index data and irregular memory access, which GPUs and matrix units handle poorly; speed-ups need high sparsity or special hardware.
2. *How does MoE change compute vs parameters?* — Each token uses only k experts, so FLOPs per token stay small while total parameters (and memory) are large.
3. *What communication does expert parallelism need?* — All-to-all: tokens are sent to the devices hosting their chosen experts and results come back.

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
- Q:: What is 2:4 sparsity? ;; A:: In every group of 4 values at most 2 are non-zero, supported by NVIDIA sparse tensor cores.
- Q:: What does an MoE router do? ;; A:: Chooses the top-k experts for each token.
- Q:: Why is load balancing important in MoE? ;; A:: Overloaded experts become bottlenecks and dropped tokens hurt quality.
- Q:: Memory cost of MoE? ;; A:: All experts' weights must be held.
- Q:: Expert parallelism communication pattern? ;; A:: All-to-all.

## You can now…
- [ ] TODO

## References
TODO
