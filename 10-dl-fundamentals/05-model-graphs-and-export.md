---
title: "Model graphs and export"
tier: brief
crash: 4w
roles: [compiler]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Model graphs and export

> **Prereqs:** [layers and ops](02-layers-and-ops.md) · **Home of:** model graphs and export · **Used by:** [PyTorch 2 compile](../14-mlir-ml-compilers/10-pytorch2-compile.md), [graph-level optimisations](../14-mlir-ml-compilers/08-graph-level-optimizations.md)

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
Python model code mixes math with control flow, logging and data handling. Compilers and runtimes need just the computation: a graph of operators with known shapes and dtypes. Export is the step that extracts it, and most deployment bugs start there.

## Mental model
```
nn.Module (Python) ──trace / capture──▶ graph (ops + tensors) ──serialise──▶ ONNX / .pt2 / StableHLO ──▶ compiler / runtime
                         ▲ breaks on: data-dependent control flow, unsupported ops, dynamic shapes
```

## Core concepts
- **ONNX**: protobuf graph with versioned **opsets**; each op has a spec. Exporters: `torch.onnx.export` (newer versions use the `torch.export`-based "dynamo" path). Views: Netron. Tools: onnx-simplifier, ONNX Runtime graph optimisations, onnxscript.
- **torch.fx**: symbolic tracing into a Python graph IR (`GraphModule`) for transformations; Dynamo produces FX graphs inside torch.compile.
- **torch.export**: sound whole-graph capture (no graph breaks allowed) to an `ExportedProgram` in **core ATen** (~180 ops) with symbolic shapes and constraints (`Dim("seq", max=8192)`); basis for ExecuTorch, AOTInductor and many vendor flows.
- **StableHLO**: JAX/TF export format for XLA and IREE.
- **Problems and fixes**:
| Problem | Fix |
|---|---|
| `if x.sum() > 0:` (data-dependent branch) | `torch.cond`, or restructure |
| custom op | register op + meta/fake kernel + decomposition or plugin |
| dynamic dims | declare symbolic dims and ranges |
| Python-side state, in-place mutation | functionalisation (export does this) |
- **Graph-level clean-up** after export: constant folding, dead-code elimination, BatchNorm folding, shape inference, layout and QDQ placement.

## In my work
Models reach the NPU mostly as ONNX (often already quantised by Quark into QDQ form). Typical issues: an op from a newer opset the importer doesn't support, shapes left dynamic that the NPU flow needs static, and QDQ placed where the compiler can't fold it. Checking the ONNX in Netron and running shape inference first saves hours.

## Across the industry
| Format | Producer | Consumers |
|---|---|---|
| ONNX | PyTorch, TF, others | ONNX Runtime + EPs, TensorRT, OpenVINO, NPU vendors |
| ExportedProgram (.pt2) | torch.export | ExecuTorch, AOTInductor, torch-mlir |
| StableHLO | JAX, TF | XLA, IREE |
| TFLite / LiteRT flatbuffer | TF, (PyTorch via converters) | mobile runtimes, NPUs via delegates |

## Gotchas
- Opset version mismatch between exporter and runtime causes "unsupported op" errors.
- Tracing silently bakes in one branch of control flow and Python constants.
- Exported dynamic dims can get specialised to the example input's size unless declared.

## Recall
- Q:: What does FX produce? ;; A:: A Python-level graph IR of a module's operations.
- Q:: What is core ATen? ;; A:: A smaller, stable set of PyTorch operators targeted by export and compilers.
- Q:: Tool to view an ONNX graph? ;; A:: Netron.
- Q:: Why do compilers want graphs? ;; A:: To see across operators for fusion, layout and scheduling.
- Q:: How are dynamic dims handled in export? ;; A:: Declared as symbolic dimensions with constraints.

## You can now…
- [ ] Export a PyTorch model with torch.export and ONNX, declaring dynamic dims
- [ ] Fix data-dependent control flow and custom ops for export
- [ ] Inspect and clean an ONNX graph before compiling

## References
- PyTorch documentation: torch.export and core ATen IR
- ONNX documentation: operators and opsets
- Netron (model viewer)
- StableHLO specification
