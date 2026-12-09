---
title: "Linear algebra and calculus"
tier: core
crash: 1w
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Linear algebra and calculus

> **Prereqs:** none · **Home of:** the maths used in ML and kernels · **Used by:** [roofline](../02-computer-architecture/10-performance-models.md), [how networks learn](../10-dl-fundamentals/01-how-networks-learn.md), [transformers](../10-dl-fundamentals/04-transformers.md)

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

Every ML model is mostly linear algebra (matrix multiplies) plus a few nonlinear functions, and training is calculus (gradients). Kernel and compiler engineers don't need proofs, but they need fluent shapes, FLOP counts, transposes and the chain rule to reason about cost, layouts and backward passes.

## Mental model

A matrix is a machine that transforms vectors; multiplying matrices chains machines. A gradient is a compass telling you which direction increases the output fastest; the chain rule passes that compass backwards through each machine.

```
 C (M×N) = A (M×K) · B (K×N)
 C[i][j] = Σ_k A[i][k] · B[k][j]        → M·N outputs × K multiply-adds = 2·M·N·K FLOPs
 shapes must match on K; result takes M from A and N from B
```

**Where the analogy breaks:** in practice the same maths appears as many batched, strided or fused operations, so shapes and layouts matter as much as the formulas.

## Core concepts

### 1. Vectors and matrices
Dot product Σ aᵢbᵢ (similarity); norms (L2 = √Σx², L1 = Σ|x|); matrix–vector (GEMV: 2·M·K FLOPs) and matrix–matrix (GEMM: 2·M·N·K FLOPs); transpose with (AB)ᵀ = BᵀAᵀ; batched matmul adds a batch dimension.

### 2. Arithmetic intensity of the basic ops
GEMM reuses data (AI grows with size); GEMV reads each weight once (AI ≈ 1–2 FLOP per element); elementwise ops do O(1) FLOPs per element. This is why matmuls are compute-bound and the rest are memory-bound.

### 3. Derivatives and gradients
The derivative measures sensitivity of an output to an input; the gradient is the vector of partial derivatives. Common ones: d/dx eˣ = eˣ, d/dx ReLU = 1 if x > 0 else 0, softmax and cross-entropy combine to (p − y).

### 4. The chain rule
d/dx f(g(x)) = f′(g(x))·g′(x); for vector functions, Jacobians multiply. Backpropagation applies it layer by layer in reverse. For y = Wx: ∂L/∂x = Wᵀ·∂L/∂y and ∂L/∂W = ∂L/∂y · xᵀ (two more matmuls), which is why backward costs ≈ 2× forward.

### 5. Other useful ideas
Matrix rank and low-rank factorisation (LoRA, compression), orthogonality (RoPE rotations), and einsum notation for describing contractions compactly.

### Running example
The repo's canonical CPU GEMM, 1024 × 1024 × 1024: 2 × 1024³ ≈ 2.15 × 10⁹ FLOPs; its training step for a linear layer adds two GEMMs of the same size for gradients.

### 🔬 P2: More maths
Jacobian-vector and vector-Jacobian products (forward vs reverse mode autodiff), numerical stability of softmax and log-sum-exp, and the FLOP counts of attention and convolution as einsums.

## In my work

Prompts:
- Write the einsum for a batched attention score computation and count its FLOPs.
- Which matrix shapes in a transformer layer are skinny enough to be memory-bound at decode?

## Across the industry

| Notation | Example |
|---|---|
| Matrix form | C = A·B |
| Index form | C[i,j] = Σ_k A[i,k]·B[k,j] |
| einsum | `einsum("ik,kj->ij", A, B)` |
| linalg (MLIR) | `linalg.matmul ins(A, B) outs(C)` |

## Gotchas

- **Counting a multiply-add as one FLOP** (it's two).
- **Shape mix-ups** when transposing in backward passes.
- **Forgetting that GEMV is memory-bound** while GEMM is compute-bound.

## Recall
- Q:: Shape of A·B for A (M×K) and B (K×N)? ;; A:: M×N.
- Q:: Why 2·M·N·K and not M·N·K? ;; A:: Each multiply-add counts as two FLOPs.
- Q:: State the chain rule. ;; A:: d/dx f(g(x)) = f′(g(x)) · g′(x).
- Q:: What is (AB)ᵀ? ;; A:: BᵀAᵀ.
- Q:: What does a dot product measure? ;; A:: Σ aᵢbᵢ: similarity scaled by the vectors' lengths (|a||b|cos θ).
- Q:: Training FLOPs vs inference FLOPs per token? ;; A:: About 6 × params for training (forward + backward) vs 2 × params for inference.

## You can now…
- [ ] Compute shapes and FLOPs for GEMM, GEMV and batched matmul.
- [ ] Explain why GEMM is compute-bound and elementwise ops are memory-bound.
- [ ] Apply the chain rule and derive the gradients of a linear layer.
- [ ] Write a matmul in index and einsum notation.

## References
- G. Strang, *Introduction to Linear Algebra* (MIT 18.06 lectures).
- K. Petersen, M. Pedersen, *The Matrix Cookbook*.
- Goodfellow et al., *Deep Learning*, chapters 2 and 6.
