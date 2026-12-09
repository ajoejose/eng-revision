---
title: "PyTorch 2 compilation"
tier: core
crash: 1w
roles: [compiler]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# PyTorch 2 compilation

> **Prereqs:** [Python for engineers](../08-build-and-codebases/07-python-for-engineers.md), [model graphs and export](../10-dl-fundamentals/05-model-graphs-and-export.md), [Triton](../12-parallel-programming/05-triton.md) · **Home of:** PyTorch 2 compilation · **Used by:** Meta-track interviews, [dynamic shapes](13-dynamic-shapes.md)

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

PyTorch's eager mode is flexible but runs one operator at a time, launching a kernel for each and moving every intermediate through memory. `torch.compile` captures Python programs into graphs without changing the user's code, then fuses and generates optimised kernels. It's how most PyTorch users get compiler speed-ups, and Meta and many AI-infra teams expect compiler engineers to understand it.

## Mental model

A simultaneous interpreter who listens to a speaker (Python) and writes down whole sentences (graphs) whenever the speech is predictable, translates them into a faster language (fused kernels), and falls back to word-by-word interpretation (eager) when the speaker improvises (graph breaks). The interpreter also notes assumptions ("the speaker uses English", "shapes are 4096") and re-translates if they change (guards).

```
 Python code
   ↓ TorchDynamo   (bytecode interception → FX graph + guards; graph breaks fall back to Python)
   ↓ AOTAutograd   (traces forward + backward together, functionalizes, decomposes to core ATen)
   ↓ Inductor      (loop-level IR, fusion, scheduling)
   ↓ codegen       Triton kernels (GPU) · C++/OpenMP (CPU) · calls to cuBLAS etc. for big matmuls
```

**Where the analogy breaks:** guards check many things (tensor shapes, dtypes, devices, Python values, global state), and too many guard failures cause recompilation storms.

## Core concepts

### 1. TorchDynamo (graph capture)
Hooks into CPython's frame evaluation, symbolically executes bytecode, and records PyTorch ops into an **FX graph**. Unsupported constructs cause **graph breaks**: the graph ends, Python runs that part eagerly, and capture resumes after. **Guards** record assumptions; if a guard fails on a later call, Dynamo recompiles (up to a cache limit).

### 2. AOTAutograd
Traces the joint forward and backward graph ahead of time, functionalizes (removes in-place mutation), decomposes ops into a smaller core set, and partitions forward from backward, choosing what to save vs recompute.

### 3. Inductor
Lowers to its own loop-level IR, decides fusions (pointwise, reductions, epilogues), schedules them, and generates **Triton** kernels for GPUs and C++/OpenMP for CPUs, calling vendor libraries for large matmuls/convs (with optional template autotuning). Modes such as `max-autotune` and CUDA graphs reduce launch overhead.

### 4. Dynamic shapes
After seeing a dimension change, Dynamo can mark it dynamic (a symbolic **SymInt**) and compile one graph valid for a range, guarded by constraints, instead of recompiling per size ([dynamic shapes](13-dynamic-shapes.md)).

### 5. Custom ops and export
`torch.library` registers custom ops (with fake/meta implementations for shape inference) so compiled graphs can include your kernels as opaque nodes. **torch.export** produces a full, sound graph of core ATen ops for deployment (AOTInductor, ExecuTorch).

### Running example
`torch.compile` on a transformer MLP (Linear → GELU → Linear): Dynamo captures one graph; AOTAutograd produces forward and backward graphs; Inductor calls cuBLAS for both matmuls and fuses bias + GELU into a Triton kernel (or into a matmul epilogue with templates), removing a full read/write of the hidden activation.

### 🔬 P2: Debugging and internals
`TORCH_LOGS` (graph_breaks, recompiles, output_code), `torch._dynamo.explain`, inspecting generated Triton in the cache, min-cut recomputation partitioning in AOTAutograd, and backend registration for custom hardware (e.g. an NPU backend receiving FX graphs).

## In my work

Prompts:
- How would an NPU vendor plug into torch.compile: a Dynamo backend receiving FX graphs, or export to ONNX / torch.export? What are the trade-offs?
- Which graph breaks would hurt an NPU backend most, and why?

## Across the industry

| | torch.compile | JAX / XLA | TensorFlow (XLA) | ONNX path |
|---|---|---|---|---|
| Capture | bytecode tracing with guards | tracing pure functions (jit) | graph mode / tf.function | export to ONNX file |
| Fallback | graph breaks to eager | none (must be traceable) | limited | unsupported ops fail or fall back per EP |
| Backend codegen | Inductor → Triton / C++ | XLA → HLO → target | XLA | runtime execution providers |

## Gotchas

- **Graph breaks in hot loops** (print, data-dependent Python control flow, unsupported ops).
- **Recompilation storms** from varying shapes or Python values in guards.
- **Benchmarking the first call** (includes compilation).
- **Custom ops without fake implementations** break tracing.

## Recall
- Q:: Default torch.compile backend? ;; A:: Inductor.
- Q:: What does Inductor generate for GPUs? ;; A:: Triton kernels.
- Q:: What triggers recompilation? ;; A:: A guard failure (new shapes, dtypes, values).
- Q:: How do you see graph breaks? ;; A:: TORCH_LOGS=graph_breaks (or torch._dynamo.explain).
- Q:: What does torch.export produce? ;; A:: A full graph of core ATen ops for deployment.

## You can now…
- [ ] Explain what Dynamo, AOTAutograd and Inductor each do.
- [ ] Explain guards, graph breaks and recompilation.
- [ ] Register a custom op so torch.compile can use it.
- [ ] Describe how an NPU backend could plug into PyTorch 2.

## References
- J. Ansel et al., *PyTorch 2: Faster Machine Learning Through Dynamic Python Bytecode Transformation and Graph Compilation*, ASPLOS 2024.
- PyTorch documentation: torch.compile, torch.export, custom operators.
- PyTorch dev-discuss posts on TorchInductor design.
