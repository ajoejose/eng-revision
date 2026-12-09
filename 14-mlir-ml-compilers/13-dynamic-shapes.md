---
title: "Dynamic shapes"
tier: brief
crash: 4w
roles: [compiler]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Dynamic shapes

> **Prereqs:** [lowering pipeline](05-lowering-pipeline.md), [tiling and fusion in MLIR](07-tiling-and-fusion-in-mlir.md) · **Home of:** dynamic shapes · **Used by:** [PyTorch 2 compile](10-pytorch2-compile.md), [LLM serving systems](../10-dl-fundamentals/10-llm-serving-systems.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Real workloads have varying sizes (batch, sequence length); compilers represent them as **symbolic** dimensions (`?` in MLIR, SymInt in PyTorch).
- Strategies: compile one generic kernel with runtime sizes, **specialise** and cache per shape, or **bucket** shapes (pad to a few sizes).
- Dynamic shapes complicate tiling (remainders), memory planning and fusion decisions.
- Too much specialisation causes recompilation storms; too little loses performance.
- Shape constraints and relations (e.g. seq_len divisible by 64) help compilers generate fast code safely.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Bucketing vs fully dynamic kernels?* — Bucketing pads to a few fixed sizes for fast specialised kernels at the cost of wasted work; dynamic kernels handle any size with some overhead for bounds and remainders.
2. *Why do dynamic shapes hurt accelerators?* — Static mapping, buffer allocation and tiling are planned at compile time; unknown sizes force conservative choices or recompilation.
3. *How does PyTorch avoid recompiling for every new length?* — It marks dimensions dynamic (symbolic) after seeing variation, compiling one kernel valid for a range with guards.

</details>
<!-- p0:end -->

---

<!-- brief page: keep the 2-minute box plus short, complete basics. Drop sections that don't apply. -->

## Why it exists
LLMs see a different sequence length on every request, and batch sizes change with load. A compiler that only handles static shapes either recompiles constantly or pads everything to the maximum. Dynamic shape support is what makes compiled models usable in serving.

## Mental model
A spectrum between one generic kernel and one kernel per shape:
```
fully dynamic ← bucketing (pad to 128, 256, 512 …) → specialise per exact shape
  one compile,         few compiles,                  best code,
  slower code          some padding waste             recompile storms
```

## Core concepts
- **Representation**: MLIR `tensor<?x4096xbf16>` with `tensor.dim` to read sizes at run time; PyTorch `SymInt` with guards; XLA traditionally static with bounded-dynamic support.
- **Guards** (torch.compile): conditions on shapes recorded when tracing (e.g. `s0 > 1`, `s0 % 16 == 0`); if a new input violates them, recompile. `mark_dynamic` and automatic dynamic after the first recompile.
- **Shape propagation**: infer output shapes symbolically (`reifyResultShapes` in MLIR) so buffers can be allocated before running.
- **Tiling with unknown sizes**: full tiles + a remainder (peeled loop), or masking (predicated loads as in Triton), or padding to a multiple.
- **Memory planning**: sizes known only at run time → dynamic allocation or an upper-bound arena.
- **Constraints help**: knowing `seq % 64 == 0` or `seq ≤ 8192` lets the compiler drop remainder code and pre-size buffers.
- **Bucketing**: common in serving (CUDA graphs captured per batch bucket in vLLM) and in NPU flows that need static shapes.

## In my work
Spatial NPUs like AIE prefer static shapes: DMA patterns, buffer sizes and core assignments are compiled in. Dynamic workloads are handled by bucketing (compile a few sequence-length variants), by runtime-parameterised DMA descriptors, or by tiling over the dynamic dimension on the host and running a fixed-size kernel many times.

## Across the industry
| Stack | Approach |
|---|---|
| torch.compile / Inductor | SymInt + guards, dynamic kernels with masks |
| XLA | static by default, padding and bucketing; bounded dynamism |
| IREE | dynamic dims through all levels |
| TensorRT | optimisation profiles (min/opt/max shapes) |
| vLLM | CUDA graphs per batch-size bucket |

## Gotchas
- A shape that changes every call (e.g. dynamic batch without marking) triggers a recompile per new size.
- Remainder loops can dominate time for small sizes.
- Padding must use neutral values (zero for sums, −∞ for max/softmax) and masks.

## Recall
- Q:: MLIR notation for a dynamic dimension? ;; A:: ? in the tensor type.
- Q:: What is shape bucketing? ;; A:: Rounding sizes up to a few predefined values.
- Q:: Cost of over-specialisation? ;; A:: Many recompilations and cache entries.
- Q:: What is a remainder loop? ;; A:: Extra code for the leftover iterations when a size isn't a multiple of the tile.
- Q:: PyTorch's symbolic integer type? ;; A:: SymInt.

## You can now…
- [ ] Choose between generic, bucketed and specialised compilation for a workload
- [ ] Explain guards and recompilation in torch.compile
- [ ] Handle remainders with peeling, masking or padding

## References
- PyTorch documentation: Dynamic shapes in torch.compile
- MLIR documentation: tensor dialect and ReifyRankedShapedTypeOpInterface
- NVIDIA TensorRT documentation: optimization profiles
