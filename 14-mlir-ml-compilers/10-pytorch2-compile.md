---
title: "PyTorch 2 compilation"
tier: core
crash: 1w
roles: [compiler]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# PyTorch 2 compilation

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** Dynamo, guards, graph breaks, AOTAutograd, Inductor, custom ops, torch.export

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- `torch.compile` = **Dynamo** (captures Python bytecode into FX graphs) + **AOTAutograd** (traces forward and backward together) + a backend, by default **Inductor**.
- Dynamo inserts **guards** (shapes, dtypes, Python values); when a guard fails it recompiles; unsupported code causes **graph breaks** back to Python.
- Inductor lowers to loop-level IR, fuses aggressively, and generates **Triton** kernels for GPUs (C++/OpenMP for CPUs), calling libraries for big matmuls.
- **Custom ops** (`torch.library`) let you plug in your own kernels and keep them compilable.
- **torch.export** produces a full graph for deployment (ExecuTorch, AOTInductor).

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *What does each part of torch.compile do?* — Dynamo captures graphs from Python with guards; AOTAutograd produces joint forward/backward graphs; Inductor fuses and generates Triton or C++ code.
2. *What is a graph break and why does it matter?* — A point where Dynamo can't capture code (unsupported Python, data-dependent control flow), splitting the graph and losing cross-boundary fusion and adding overhead.
3. *How do you add a custom kernel that works with torch.compile?* — Register it as a custom op with torch.library (with a fake/meta implementation for shapes), so Dynamo and Inductor treat it as an opaque op.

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
- Q:: Default torch.compile backend? ;; A:: Inductor.
- Q:: What does Inductor generate for GPUs? ;; A:: Triton kernels.
- Q:: What triggers recompilation? ;; A:: A guard failure (new shapes, dtypes, values).
- Q:: How do you see graph breaks? ;; A:: TORCH_LOGS=graph_breaks (or torch._dynamo.explain).
- Q:: What does torch.export produce? ;; A:: A full graph of core ATen ops for deployment.

## You can now…
- [ ] TODO

## References
TODO
