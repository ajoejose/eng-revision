---
title: "The lowering pipeline"
tier: core
crash: 72h
roles: [compiler]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# The lowering pipeline

> **Prereqs:** [MLIR core](01-mlir-core.md), [rewriting and conversion](04-rewriting-and-conversion.md), [loop transformations](../13-compilers/09-loop-transformations.md) · **Home of:** the end-to-end ML lowering pipeline · **Used by:** [MLIR-AIE](09-mlir-aie-iron-air.md), [IREE, XLA and TVM](12-iree-xla-tvm.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- A typical ML pipeline: framework graph (torch / tosa / stablehlo) → **linalg on tensors** → **bufferization** (tensors → memrefs) → loops (**scf / affine**) → **vector** → **llvm** or a target dialect.
- **Fusion and tiling** happen on linalg, where ops still describe what they compute (indexing maps, iterator types).
- **Bufferization** decides memory: which tensors become buffers, which updates can happen in place.
- **Vectorisation** turns inner tiles into vector ops that map onto SIMD or matrix units; lowering then targets LLVM, SPIR-V, NVVM or an accelerator dialect such as `aie`.
- Debug a pipeline with `--mlir-print-ir-after-all` and reproduce a failing step with `mlir-opt` on the printed IR.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Trace linalg.matmul to hardware.* — linalg.matmul on tensors → tile (and fuse) into loops over smaller matmuls → bufferize → scf.for loops over memref subviews → vectorise the inner tile (vector.contract) → lower to LLVM intrinsics or a target dialect → codegen.
2. *Why tile before bufferization?* — On tensors, tiling and fusion are pure value rewrites with no aliasing concerns; after bufferization you must reason about memory and in-place updates.
3. *Where do you fuse elementwise ops into a matmul?* — At the linalg level, by fusing producer/consumer ops into the tiled loop so the intermediate stays in a tile instead of a full tensor.

</details>
<!-- p0:end -->

---

## Why it exists

An ML compiler's job is to take a model graph and produce efficient code for hardware. In MLIR that's a sequence of dialect levels, each with its own optimisations. Knowing the standard pipeline lets you place any optimisation at the right level, debug where something went wrong, and explain your own compiler's design in interviews ("trace a matmul to hardware" is a common question).

## Mental model

Building a house: architect's plan (graph), floor plans per room (tensor ops), construction schedule (loops), crews and tools assigned (vectors, hardware units), then actual nails (instructions). Decisions belong at specific stages: you choose room layouts on the floor plan, not with a hammer in hand.

```
 framework graph   torch / tosa / stablehlo          (import)
       ↓
 linalg on tensors  fusion, tiling, padding, packing   ← most optimisation here
       ↓
 bufferization      tensors → memrefs, in-place decisions
       ↓
 loops              scf / affine: loop transforms, parallel mapping
       ↓
 vector             vectorisation, unroll/distribution to hardware vectors
       ↓
 target             llvm / nvvm / rocdl / spirv / aie   → codegen
```

**Where the analogy breaks:** real pipelines interleave levels (e.g. tile on tensors, vectorise, then bufferize) and differ per target.

## Core concepts

### 1. Import
Frontends produce `torch`, `tosa` or `stablehlo` ops, which are then lowered to `linalg` (structured ops with indexing maps), `tensor` and `arith`.

### 2. Tensor-level optimisation (linalg on tensors)
Fusion of elementwise producers/consumers, tiling for parallelism and memory levels, padding and packing for hardware shapes, all as value rewrites without aliasing concerns ([tiling and fusion](07-tiling-and-fusion-in-mlir.md)).

### 3. Bufferization
One-Shot Bufferize turns tensors into memrefs, choosing in-place updates where safe ([bufferization](06-bufferization.md)).

### 4. Loop level
Tiled linalg ops become `scf.for` / `scf.forall` loops (or `affine`); parallel loops are mapped to threads, blocks or cores (`gpu` dialect, or hardware-specific mapping).

### 5. Vector level
Inner tiles become `vector` ops (`vector.contract`, `vector.transfer_read/write`), then are unrolled and lowered to the hardware's native vector sizes and instructions.

### 6. Target lowering
Conversion to the `llvm` dialect (CPU), `nvvm` / `rocdl` (GPUs), `spirv` (Vulkan), or a custom dialect (e.g. `aie` for AI Engine configuration plus LLVM IR for the cores), then translation and codegen.

### Running example: one matmul, step by step
1. `linalg.matmul` on 128×256 · 256×64 tensors.
2. Tile by 32×32 (and K by 64) → `scf.forall` over output tiles containing smaller `linalg.matmul`s on `tensor.extract_slice`s.
3. Bufferize → loops over `memref.subview`s.
4. Vectorise the inner tile → `vector.contract` with `vector.transfer_read`s.
5. Lower vectors to target instructions (FMA on CPU, MMA on GPU, `aievec`/intrinsics on AIE) and loops to LLVM.

Debug it with `mlir-opt --mlir-print-ir-after-all` (or `--mlir-print-ir-after-failure`) and rerun any single step on the printed IR.

> Syntax note: MLIR's textual syntax and pass names change between releases; examples follow recent upstream and should be checked against the version you build.

### 🔬 P2: Design choices between pipelines
Where to tile (tensors vs memrefs), whether to use `affine` analysis, how to distribute vectors across threads, when to call microkernels instead of generating code, and how dynamic shapes change each stage.

## In my work

Prompts:
- Write the stages of the public mlir-aie / IRON flow for a matmul and say where tiling, data movement and kernel compilation happen.
- At which stage would you fuse a requantisation, and why not later?

## Across the industry

| Pipeline | Import | Optimise | Codegen |
|---|---|---|---|
| IREE | stablehlo / tosa / torch → linalg | dispatch formation, tiling, data tiling | LLVM CPU, SPIR-V, CUDA, ROCm |
| torch-mlir → upstream | torch → linalg | linalg transforms | LLVM, others |
| Triton | Python → tt | tt → ttg (layouts, pipelining) | LLVM → PTX / AMDGCN |
| mlir-aie | IRON / AIR / linalg | placement, ObjectFIFO lowering | aie config + Peano for cores |

## Gotchas

- **Lowering to loops before fusing:** fusion becomes much harder.
- **Bufferizing too early:** aliasing makes tensor-level rewrites invalid.
- **Mismatched vector sizes** between the vector dialect and hardware (unrolling missing).
- **Reading only the final IR** when debugging; print after each pass.

## Recall
- Q:: What does bufferization do? ;; A:: Converts tensor values into memref buffers, deciding allocations, copies and in-place updates.
- Q:: Which dialect describes structured ops with indexing maps? ;; A:: linalg.
- Q:: What dialect represents SIMD-like operations before LLVM? ;; A:: vector.
- Q:: Which flag prints the IR after every pass? ;; A:: --mlir-print-ir-after-all.
- Q:: What does linalg tiling produce? ;; A:: Loops (scf.for or scf.forall) over smaller linalg ops on slices of the original operands.
- Q:: Name two frontend dialects that feed linalg. ;; A:: tosa and stablehlo (also torch via torch-mlir).

## You can now…
- [ ] List the levels of an ML lowering pipeline and what happens at each.
- [ ] Trace a linalg.matmul from tensors to hardware.
- [ ] Say at which level fusion, tiling, bufferization and vectorisation belong, and why.
- [ ] Debug a pipeline with print-IR flags and mlir-opt.

## References
- mlir.llvm.org: Linalg dialect rationale, Bufferization, Vector dialect documentation.
- IREE documentation: compiler pipeline overview.
- github.com/Xilinx/mlir-aie documentation.
