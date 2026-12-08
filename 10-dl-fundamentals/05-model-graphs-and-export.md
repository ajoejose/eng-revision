---
title: "Model graphs and export"
tier: brief
crash: 4w
roles: [compiler]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Model graphs and export

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** ONNX, FX graphs, torch.export and core ATen

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Compilers need the model as a **graph** of operators, not Python code.
- **ONNX**: a standard serialized graph format with versioned operator sets; widely used to move models between frameworks and runtimes.
- **FX** (PyTorch) traces Python into a graph IR for transformations; **torch.export** produces a sound, full graph in core ATen operators for deployment.
- Export challenges: data-dependent control flow, dynamic shapes, custom ops.
- Graph-level tools then optimise: fusion, constant folding, layout changes, quantisation.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *ONNX vs torch.export?* — ONNX is a framework-neutral file format with standard ops; torch.export captures a PyTorch program as a full graph of core ATen ops with shape constraints, used by PyTorch deployment paths like ExecuTorch.
2. *Why is exporting a model hard?* — Python control flow that depends on data, dynamic shapes, and custom or unsupported ops don't map cleanly to a static graph.
3. *What is an opset in ONNX?* — A versioned set of operator definitions; models declare which opset they use.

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
- Q:: What does FX produce? ;; A:: A Python-level graph IR of a module's operations.
- Q:: What is core ATen? ;; A:: A smaller, stable set of PyTorch operators targeted by export and compilers.
- Q:: Tool to view an ONNX graph? ;; A:: Netron.
- Q:: Why do compilers want graphs? ;; A:: To see across operators for fusion, layout and scheduling.
- Q:: How are dynamic dims handled in export? ;; A:: Declared as symbolic dimensions with constraints.

## You can now…
- [ ] TODO

## References
TODO
