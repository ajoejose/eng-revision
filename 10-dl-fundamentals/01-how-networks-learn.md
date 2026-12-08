---
title: "How neural networks learn"
tier: core
crash: 1w
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# How neural networks learn

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** forward pass, loss, backpropagation as the chain rule, optimisers (SGD, Adam), autograd

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Training loop: **forward pass** computes predictions → **loss** measures error → **backward pass** computes gradients → **optimiser** updates weights.
- **Backpropagation** is the chain rule applied in reverse through the computation graph; frameworks do it automatically (**autograd**).
- The backward pass needs the forward **activations**, so training uses much more memory than inference; activation checkpointing recomputes them to save memory.
- Optimisers: **SGD** (with momentum) and **Adam/AdamW** (per-parameter adaptive steps; stores two extra values per weight).
- Cost: training ≈ 3× the forward FLOPs (forward + ~2× backward) → ≈ 6 × params per token.

**Must-know numbers and formulas**
- Training FLOPs ≈ 6 × params × tokens.
- Adam memory ≈ weights + gradients + 2 moment estimates (plus FP32 master weights in mixed precision).

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *What does backprop compute and how?* — Gradients of the loss with respect to every parameter, by applying the chain rule from the loss backwards through each operation, reusing intermediate results.
2. *Why does training need more memory than inference?* — It stores activations for the backward pass, plus gradients and optimiser state (Adam keeps two moments per parameter).
3. *What is activation checkpointing?* — Storing only some activations and recomputing the rest during the backward pass, trading compute for memory.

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
- Q:: Four steps of a training step? ;; A:: Forward, loss, backward, optimiser update.
- Q:: What does autograd record? ;; A:: The graph of operations so it can apply the chain rule backward.
- Q:: Extra state Adam stores per parameter? ;; A:: First and second moment estimates.
- Q:: Backward FLOPs vs forward? ;; A:: About twice the forward.
- Q:: What is a learning rate? ;; A:: The step size of each parameter update.

## You can now…
- [ ] TODO

## References
TODO
