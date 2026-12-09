---
title: "Graph-level optimisations"
tier: core
crash: 1w
roles: [compiler]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Graph-level optimisations

> **Prereqs:** [layers and ops](../10-dl-fundamentals/02-layers-and-ops.md), [compiler graph algorithms](../13-compilers/06-graph-algorithms-for-compilers.md), [tiling and fusion in MLIR](07-tiling-and-fusion-in-mlir.md) · **Home of:** ML graph-level optimisations · **Used by:** [PyTorch 2](10-pytorch2-compile.md), [IREE, XLA and TVM](12-iree-xla-tvm.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Graph passes see whole models: **operator fusion**, **constant folding** (precompute with known weights), **CSE**, dead-op removal.
- **Layout propagation** picks data layouts (NHWC, blocked) once and removes redundant transposes.
- **Memory planning** uses tensor lifetimes to reuse buffers (interval colouring), cutting peak memory.
- Fusion rules: elementwise into producers/consumers, reductions with care, no fusion that recomputes expensive work or breaks parallelism.
- Quantisation passes fold scales and requantise between fused ops.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *When is fusion illegal or unprofitable?* — Illegal if it breaks dependences or needs a full reduction before the consumer can start; unprofitable if it recomputes expensive work, overflows on-chip memory or registers, or reduces parallelism.
2. *How does memory planning cut memory use?* — It computes each tensor's live interval and assigns non-overlapping lifetimes to the same buffer, like register allocation for memory.
3. *Why propagate layouts globally?* — Choosing per op inserts many transposes; picking a consistent layout through the graph removes them.

</details>
<!-- p0:end -->

---

## Why it exists

Before generating kernels, a compiler sees the whole model graph: hundreds of operators, many of them memory-bound. Decisions at this level (which ops run together, which layouts tensors use, which buffers share memory, what can be computed at compile time) often matter more than any single kernel's tuning. Most of an ML compiler's speed-up over eager execution comes from here.

## Mental model

Planning a city's bus routes before tuning individual buses. Merging routes that serve the same passengers (fusion), choosing one-way systems so buses don't keep turning around (layouts), reusing depots (memory planning) and printing timetables in advance (constant folding) matter more than making one bus slightly faster.

```
 Before:  conv → add(bias) → relu → transpose → matmul → transpose → softmax
 After:   [conv+bias+relu]  →  [matmul (layout chosen to avoid both transposes)]  →  [softmax]
          3 kernels instead of 7, two fewer full-tensor round trips through memory
```

**Where the analogy breaks:** fusion has hard limits (on-chip memory, registers, legality) and decisions interact, so compilers use heuristics or search.

## Core concepts

### 1. Operator fusion
- **Elementwise into producers/consumers** (epilogue/prologue fusion): almost always good.
- **Reduction fusion** (e.g. softmax, layernorm into neighbours): good with care.
- **Horizontal fusion:** independent ops sharing inputs launched as one kernel.
Limits: legality (dependences), recomputation cost, on-chip capacity, and parallelism.

### 2. Constant folding and weight pre-processing
Ops whose inputs are constants (weight transposes, packing, quantisation of weights, folding batch-norm into conv) are computed at compile time.

### 3. Layout propagation
Choose layouts (NHWC, blocked, tiled weight formats) per tensor, propagate them through layout-agnostic ops (elementwise), and cancel transpose pairs. One consistent choice avoids repeated relayout copies.

### 4. Memory planning
Compute each tensor's live interval; assign tensors with non-overlapping lifetimes to the same memory (interval colouring, like register allocation). Reduces peak memory, which matters on devices with small memories.

### 5. CSE, DCE and algebraic simplification
Remove duplicate subgraphs and unused outputs; simplify patterns (multiply by one, reshape of reshape, transpose of transpose).

### 6. Partitioning for heterogeneous targets
Split the graph between devices (NPU-supported ops vs CPU/GPU fallback), minimising transfers; ONNX Runtime execution providers do this.

### Running example
A transformer block: fuse QKV projections horizontally, use FlashAttention-style fused attention, fuse bias + GELU into the FFN's first matmul epilogue, fuse residual add + layernorm, and plan buffers so activations reuse memory between layers.

### 🔬 P2: Search and cost models
Fusion and layout decisions as search problems (e.g. via cost models or measured autotuning), e-graphs (equality saturation) for exploring algebraically equivalent graphs, and partitioning heuristics for multi-device execution.

## In my work

Prompts:
- Which graph-level optimisations matter most for an NPU with small on-chip memory and shared DDR?
- How should a compiler decide which ops fall back to the CPU, and what does the transfer cost depend on?

## Across the industry

| | XLA | Inductor | TensorRT | ONNX Runtime | TVM / IREE |
|---|---|---|---|---|---|
| Fusion | aggressive, heuristic | scheduler-based | layer fusion, tactics | graph optimisers + EP fusion | dispatch formation / fusion passes |
| Layouts | layout assignment pass | channels-last, etc. | format selection | layout transforms | layout passes, data tiling |
| Memory planning | buffer assignment | memory reuse | builder | memory pattern planner | memory planning passes |

## Gotchas

- **Fusing into kernels that then can't use matrix units** (an unsupported epilogue).
- **Layout thrash:** inconsistent choices insert many transposes.
- **Over-aggressive fusion** that recomputes expensive ops.
- **Memory planning that ignores in-place opportunities** or alias constraints.

## Recall
- Q:: What is constant folding at graph level? ;; A:: Evaluating ops whose inputs are all constants (e.g. weight transforms) at compile time.
- Q:: Algorithm used for buffer reuse? ;; A:: Interval scheduling or colouring over tensor lifetimes.
- Q:: What is a horizontal fusion? ;; A:: Merging independent ops that share inputs or run side by side.
- Q:: Why remove transposes? ;; A:: They're pure data movement.
- Q:: What does dead-op elimination remove? ;; A:: Ops whose results are unused.

## You can now…
- [ ] List the main graph-level optimisations and what each saves.
- [ ] Explain when fusion is illegal or unprofitable.
- [ ] Explain layout propagation and memory planning.
- [ ] Plan the fusions for a transformer block.

## References
- T. Chen et al., *TVM: An Automated End-to-End Optimizing Compiler for Deep Learning*, OSDI 2018.
- OpenXLA documentation: XLA architecture and fusion.
- PyTorch Inductor design documentation.
