---
title: "How neural networks learn"
tier: core
crash: 1w
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# How neural networks learn

> **Prereqs:** [linear algebra and calculus](../01-foundations/06-linear-algebra-and-calculus.md), [numerics](../01-foundations/08-numerics.md) · **Home of:** forward/backward passes, autograd, optimisers · **Used by:** [training vs inference](08-training-vs-inference.md), [PyTorch 2](../14-mlir-ml-compilers/10-pytorch2-compile.md)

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

Compiler and kernel engineers don't need to design models, but they do need to know what training computes: which tensors exist, which must be saved, what the backward pass costs, and why memory explodes during training. These facts drive decisions like activation checkpointing, recomputation in AOTAutograd, mixed precision and optimiser-state sharding.

## Mental model

Tuning a radio by ear. You play the signal (forward pass), hear how far off it is (loss), work out which way each knob should turn to reduce the error (gradients, via the chain rule going backwards through the circuit), and nudge every knob a little (optimiser step). Repeat millions of times.

```
 forward:   x ─► [W1] ─► h1 ─► relu ─► a1 ─► [W2] ─► y ─► loss(y, target)
                         saved       saved
 backward:  dW1 ◄── dh1 ◄── relu' ◄── da1 ◄── dW2, dy ◄── dloss/dy
 update:    W ← W − lr · (optimiser-processed gradient)
```

**Where the analogy breaks:** a network has billions of knobs, and the backward pass computes all their gradients in one sweep, costing only about twice the forward pass.

## Core concepts

### 1. Forward pass and loss
Layers transform inputs into predictions; the loss (cross-entropy for classification and language models, MSE for regression) is a single number measuring error.

### 2. Backpropagation
Apply the chain rule backwards through the computation graph. Each op has a backward rule: for y = W·x, the gradients are ∂L/∂x = Wᵀ·∂L/∂y and ∂L/∂W = ∂L/∂y·xᵀ. Each linear layer's backward therefore needs two matmuls (for input and weight gradients), which is why backward ≈ 2× forward FLOPs, and training ≈ **6 × params × tokens** FLOPs in total.

### 3. Autograd
Frameworks record the graph of operations during the forward pass (eagerly, like PyTorch, or traced, like JAX) and run the backward rules in reverse topological order. Compilers like AOTAutograd trace forward and backward together so they can be optimised jointly.

### 4. Saved activations and memory
Backward rules need forward values (inputs of matmuls, outputs of activations). Storing them is usually the largest memory cost for big batches and long sequences. **Activation checkpointing** saves only some and recomputes the rest during backward: more FLOPs, less memory.

### 5. Optimisers
- **SGD (with momentum):** one extra buffer per parameter.
- **Adam/AdamW:** first and second moment estimates per parameter (two extra buffers), adaptive per-parameter step sizes; the default for transformers.
With mixed precision, training holds BF16 weights and gradients plus FP32 master weights and Adam moments: about **16 bytes per parameter** before activations.

### Running example
One linear layer of the GEMM thread, y = W·x with W 4096×4096 and a batch of 4096 tokens: forward is one 4096³ GEMM (1.37 × 10¹¹ FLOPs); backward is two more of the same size (input and weight gradients), so a training step for this layer costs ≈ 4.1 × 10¹¹ FLOPs and requires keeping x (the layer's input) until backward.

### 🔬 P2: Training-system topics
Gradient accumulation, loss scaling for FP16, optimiser fusion (multi-tensor apply), recomputation strategies chosen by min-cut (AOTAutograd's partitioner), and ZeRO/FSDP sharding of optimiser state ([distributed](12-distributed-and-collectives.md)).

## In my work

Prompts:
- NPUs like XDNA are inference-focused. Which training concepts still matter for an inference compiler (e.g. folding batch-norm, frozen weights)?
- How would supporting on-device fine-tuning change memory planning on an NPU?

## Across the industry

| | PyTorch | JAX | TensorFlow |
|---|---|---|---|
| Autograd style | dynamic tape (eager), AOTAutograd for compile | function transformations (grad, jit) | GradientTape / graph |
| Checkpointing | torch.utils.checkpoint, selective AC | jax.checkpoint (remat) | recompute_grad |

## Gotchas

- **Forgetting activation memory** when estimating training memory.
- **Counting only forward FLOPs** for training cost (use ≈ 3× forward).
- **Updating BF16 weights directly** without FP32 master copies loses small updates.

## Recall
- Q:: Four steps of a training step? ;; A:: Forward, loss, backward, optimiser update.
- Q:: What does autograd record? ;; A:: The graph of operations so it can apply the chain rule backward.
- Q:: Extra state Adam stores per parameter? ;; A:: First and second moment estimates.
- Q:: Backward FLOPs vs forward? ;; A:: About twice the forward.
- Q:: What is a learning rate? ;; A:: The step size of each parameter update.

## You can now…
- [ ] Explain forward, loss, backward and update for a simple network.
- [ ] Derive the gradients of a linear layer and why backward ≈ 2× forward.
- [ ] Explain what must be saved for backward and what checkpointing trades.
- [ ] Estimate training memory per parameter with Adam and mixed precision.

## References
- I. Goodfellow, Y. Bengio, A. Courville, *Deep Learning*, chapter 6 (backpropagation).
- A. Karpathy, *micrograd* and *Neural Networks: Zero to Hero* lectures.
- PyTorch documentation: Autograd mechanics.
