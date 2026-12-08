---
title: "Probability and statistics"
tier: brief
crash: none
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Probability and statistics

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** mean and variance, distributions, softmax as a distribution, measurement noise and confidence intervals for benchmarks

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- **Mean** is the average; **variance** the average squared deviation; **standard deviation** its square root.
- Softmax turns scores into a **probability distribution**: non-negative and summing to 1.
- Common distributions: normal (weights init, noise), uniform, categorical (token sampling).
- Benchmarks are noisy: report **median** (robust to outliers), spread, and run count; use enough runs to separate real changes from noise.
- Sampling from a model: temperature scales logits before softmax; top-k / top-p restrict the candidate set.

**Must-know numbers and formulas**
- 95% interval of the mean ≈ mean ± 1.96 × σ/√n (for large n).

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Why report the median for benchmark times?* — Timing distributions are skewed by outliers (interrupts, cache misses); the median is robust to them.
2. *What does temperature do in sampling?* — Divides logits before softmax: < 1 sharpens the distribution, > 1 flattens it.
3. *How do you tell if a 2% speed-up is real?* — Repeat runs, check that the difference exceeds the run-to-run variation (confidence intervals don't overlap), and control clocks and noise.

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
- Q:: Define variance. ;; A:: The mean of squared deviations from the mean.
- Q:: What does softmax output? ;; A:: A probability distribution over classes or tokens.
- Q:: Mean vs median robustness? ;; A:: The median is robust to outliers; the mean isn't.
- Q:: What is top-p (nucleus) sampling? ;; A:: Sampling from the smallest set of tokens whose probabilities sum to at least p.
- Q:: How does the standard error shrink with more runs? ;; A:: As 1/√n.

## You can now…
- [ ] TODO

## References
TODO
