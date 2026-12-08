---
title: "Linear algebra and calculus"
tier: core
crash: 1w
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Linear algebra and calculus

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** vectors, matrices, GEMM and its 2·M·N·K FLOPs, transpose, norms, derivatives, chain rule, gradients

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Vectors and matrices are the language of ML: a layer is mostly a matrix multiply plus an elementwise function.
- **GEMM**: C(M×N) = A(M×K) · B(K×N); each output is a dot product of length K; total **2·M·N·K** FLOPs.
- Transpose swaps rows and columns; (AB)ᵀ = BᵀAᵀ. Norms measure size: L2 = √Σx², L1 = Σ|x|.
- A **derivative** measures how an output changes with an input; the **gradient** is the vector of partial derivatives.
- The **chain rule** (d/dx f(g(x)) = f′(g(x))·g′(x)) is how backpropagation computes gradients through layers.

**Must-know numbers and formulas**
- GEMM FLOPs = 2·M·N·K · GEMV (M×K by K) = 2·M·K.
- For y = Wx, ∂L/∂x = Wᵀ ∂L/∂y and ∂L/∂W = (∂L/∂y) xᵀ.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *FLOPs of a 4096 × 4096 × 4096 GEMM?* — 2 × 4096³ ≈ 1.37 × 10¹¹.
2. *What is the gradient of L with respect to W for y = Wx?* — ∂L/∂W = (∂L/∂y) xᵀ, an outer product.
3. *Why does the chain rule matter for ML systems?* — Backprop applies it layer by layer in reverse, so the backward pass needs stored activations and costs about twice the forward FLOPs.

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
- Q:: Shape of A·B for A (M×K) and B (K×N)? ;; A:: M×N.
- Q:: Why 2·M·N·K and not M·N·K? ;; A:: Each multiply-add counts as two FLOPs.
- Q:: State the chain rule. ;; A:: d/dx f(g(x)) = f′(g(x)) · g′(x).
- Q:: What is (AB)ᵀ? ;; A:: BᵀAᵀ.
- Q:: What does a dot product measure? ;; A:: Σ aᵢbᵢ: similarity scaled by the vectors' lengths (|a||b|cos θ).
- Q:: Training FLOPs vs inference FLOPs per token? ;; A:: About 6 × params for training (forward + backward) vs 2 × params for inference.

## You can now…
- [ ] TODO

## References
TODO
