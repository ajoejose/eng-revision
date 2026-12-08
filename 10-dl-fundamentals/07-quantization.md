---
title: "Quantisation"
tier: core
crash: 1w
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Quantisation

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** symmetric vs asymmetric, per-tensor/channel/group, scales and zero points, PTQ vs QAT, GPTQ, AWQ, SmoothQuant

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Quantisation maps real values to low-bit integers: **real = scale × (q − zero_point)**.
- **Symmetric** (zero point 0) is simpler for weights; **asymmetric** fits skewed ranges such as post-ReLU activations.
- Granularity: **per-tensor**, **per-channel** (standard for weights), **per-group** (blocks of e.g. 32–128 values, common for LLM int4).
- **PTQ** calibrates after training (fast); **QAT** simulates quantisation during training (better accuracy at low bits).
- LLM methods: **GPTQ** (error-compensating rounding), **AWQ** (protect salient channels), **SmoothQuant** (move activation outliers into weights).

**Must-know numbers and formulas**
- int8 symmetric: scale = max|x| / 127.
- Requantise accumulators: q_out = round(acc × (s_a·s_w / s_out)) + z_out.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Symmetric vs asymmetric quantisation?* — Symmetric uses zero point 0 and a range of ±max (simpler math, good for weights); asymmetric adds a zero point to cover ranges like [0, 6] fully (better for activations).
2. *Why per-channel scales for weights?* — Output channels can have very different ranges; one scale per channel keeps precision for small-range channels.
3. *What problem does SmoothQuant solve?* — Activation outliers make int8 activations inaccurate; it scales them down per channel and scales weights up equivalently, so both quantise well.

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
- Q:: Quantisation formula? ;; A:: real = scale × (q − zero_point).
- Q:: PTQ vs QAT? ;; A:: Post-training calibration vs training with simulated quantisation.
- Q:: What do you accumulate int8 products in? ;; A:: int32.
- Q:: What is requantisation? ;; A:: Rescaling an int32 accumulator to the output's int8 scale and zero point.
- Q:: What does weight-only int4 (W4A16) mean? ;; A:: Weights stored in int4 and dequantised on the fly; activations stay 16-bit.

## You can now…
- [ ] TODO

## References
TODO
