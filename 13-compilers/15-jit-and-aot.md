---
title: "JIT and AOT compilation"
tier: brief
crash: none
roles: [compiler]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# JIT and AOT compilation

> **Prereqs:** [LLVM in practice](14-llvm-in-practice.md), [pipeline and LLVM IR](01-pipeline-and-llvm-ir.md) · **Home of:** JIT vs AOT compilation · **Used by:** [PyTorch 2 compile](../14-mlir-ml-compilers/10-pytorch2-compile.md), [Triton compiler](../14-mlir-ml-compilers/11-triton-compiler.md), [dynamic shapes](../14-mlir-ml-compilers/13-dynamic-shapes.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- **AOT** (ahead-of-time) compiles before running: no runtime compile cost, but must handle all inputs generically.
- **JIT** compiles at runtime: can specialise on actual shapes, types and hardware, at the cost of compile latency and memory.
- LLVM's **ORC** JIT, PyTorch's `torch.compile`, JAX/XLA and Triton all compile at runtime and cache results.
- ML often uses JIT for dynamic shapes or flexibility and AOT for deployment (export, mobile, NPUs).
- Caching and recompilation policy (guards) decide JIT overhead.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *When choose JIT over AOT for ML?* — When shapes or code vary at runtime and specialisation pays off, such as research and training; AOT suits deployment where start-up time, binary size and predictability matter.
2. *What is a guard in torch.compile?* — A runtime check (e.g. on shapes or types) deciding whether cached compiled code is still valid or needs recompiling.
3. *Why do NPUs usually compile ahead of time?* — Mapping and scheduling for a spatial array is expensive, and devices want fast, predictable start-up.

</details>
<!-- p0:end -->

---

<!-- brief page: keep the 2-minute box plus short, complete basics. Drop sections that don't apply. -->

## Why it exists
When to compile is a design choice with big consequences: AOT gives zero start-up cost and predictable deployment; JIT gives specialisation to the actual shapes, types and hardware. ML stacks use both, often in the same product.

## Mental model
```
AOT:  source/model ─compile (offline)─▶ binary ─▶ run      cost paid once, before deployment; must be generic
JIT:  run ─▶ observe inputs ─compile─▶ cache ─▶ run fast  cost paid at run time; specialised; needs guards
```

## Core concepts
| | AOT | JIT |
|---|---|---|
| Start-up | instant | compile latency (ms to minutes) |
| Specialisation | limited (must cover all inputs) | exact shapes, dtypes, hardware features |
| Deployment | binary only, no compiler on device | compiler shipped with the runtime |
| Debuggability | easier, reproducible | harder (code depends on run-time inputs) |

- **LLVM ORC JIT**: layered JIT APIs (compile, link, lazy compilation, remote execution); used by Julia, LLDB expressions, Clang REPL, some database engines.
- **Tiered JITs** (JVM HotSpot, V8, .NET): interpret → baseline compile → optimise hot code with profiling data; deoptimise when assumptions break.
- **ML JITs**:
  - **torch.compile**: Dynamo captures graphs at first call, guards on shapes/dtypes, Inductor generates Triton/C++; recompiles on guard failure.
  - **JAX/XLA**: `jit` traces once per input signature (shapes, dtypes, static args), compiles with XLA, caches.
  - **Triton**: compiles each kernel per specialisation on first launch; disk cache.
- **ML AOT**: `torch.export` + AOTInductor, TensorRT engines (built per GPU and shape profile), TVM/IREE modules, NPU compilers producing device binaries offline; mobile/edge always AOT.
- **Hybrid**: AOT-compile the common shapes (buckets), JIT the rest; persistent compile caches across runs (Triton cache, XLA persistent cache, Inductor FX graph cache).

## In my work
NPU deployment is AOT: the model is compiled to AIE configurations, ELFs and DMA programs before it reaches the laptop, because compile times for spatial mappings are long and the device has no compiler at run time. JIT-like behaviour appears as compile-on-first-use with on-disk caches (e.g. ONNX Runtime EP context caches) so the cost is paid once per model and shape.

## Across the industry
| System | Mode |
|---|---|
| CUDA (nvcc) | AOT SASS + embedded PTX JIT-compiled by the driver for new GPUs |
| torch.compile, JAX jit, Triton | JIT with caches |
| TensorRT, AOTInductor, ExecuTorch, NPU vendor compilers | AOT |
| V8, HotSpot | tiered JIT |

## Gotchas
- JIT compile time on the first request causes latency spikes in serving; warm up or pre-compile.
- Caches keyed on the wrong things give stale or mismatched binaries after upgrades.
- AOT binaries built for one GPU architecture may not run (or run slowly via PTX JIT) on another.

## Recall
- Q:: What does LLVM provide for JIT? ;; A:: ORC.
- Q:: Main cost of JIT? ;; A:: Compile time at runtime.
- Q:: Main benefit of JIT? ;; A:: Specialisation to actual inputs and hardware.
- Q:: Does Triton JIT-compile kernels? ;; A:: Yes, on first use for each configuration, with caching.
- Q:: What causes recompilation in torch.compile? ;; A:: A guard failing, e.g. new shapes or dtypes.

## You can now…
- [ ] Compare JIT and AOT on start-up, specialisation and deployment
- [ ] Explain how torch.compile, JAX jit and Triton cache and recompile
- [ ] Choose AOT, JIT or hybrid for a deployment

## References
- LLVM documentation: ORC design and implementation
- PyTorch documentation: torch.compile and torch.export
- JAX documentation: jit and compilation cache
- NVIDIA CUDA documentation: JIT compilation and compatibility
