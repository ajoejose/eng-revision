---
title: "A tour of dialects"
tier: brief
crash: 1w
roles: [compiler]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# A tour of dialects

> **Prereqs:** [MLIR core](01-mlir-core.md) · **Home of:** the upstream dialect map · **Used by:** [lowering pipeline](05-lowering-pipeline.md), [bufferization](06-bufferization.md), [mlir-aie, IRON and AIR](09-mlir-aie-iron-air.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- `func` (functions, calls), `arith` and `math` (scalar/vector arithmetic), `scf` (structured loops and ifs), `cf` (unstructured branches).
- `affine` (loops and accesses with affine bounds, for polyhedral-style analysis), `linalg` (structured ops on tensors or buffers with indexing maps).
- `tensor` (immutable values) vs `memref` (buffers with layout); `bufferization` connects them.
- `vector` (n-D vectors, contractions, transfers), `gpu` / `nvgpu` / `amdgpu`, `llvm` (LLVM IR in MLIR).
- Front-end dialects: `tosa`, `stablehlo`, `torch` (torch-mlir); target dialects like `aie` for the AI Engine.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *tensor vs memref?* — tensor is an immutable SSA value with no memory identity (good for optimisation); memref is a reference to a buffer with shape, layout and address space (needed for codegen).
2. *Why does linalg exist?* — It describes operations by indexing maps and iterator types, so tiling, fusion and vectorisation can be written once for all structured ops.
3. *affine vs scf?* — affine restricts bounds and indices to affine functions, enabling exact dependence analysis; scf allows arbitrary bounds with structured control flow.

</details>
<!-- p0:end -->

---

<!-- brief page: keep the 2-minute box plus short, complete basics. Drop sections that don't apply. -->

## Why it exists
MLIR's value is reuse: instead of one monolithic IR, a compiler is a path through dialects, each at one level of abstraction. Knowing what each upstream dialect is for lets you read any MLIR-based compiler (IREE, torch-mlir, Triton, mlir-aie) quickly.

## Mental model
A staircase from model graph to machine:
```
tosa / stablehlo / torch        model-level ops (conv, matmul, softmax)
        ↓
linalg  (on tensor)             structured ops + indexing maps: tile, fuse here
        ↓  bufferization
linalg / memref                 same ops on buffers with layouts
        ↓
scf / affine + vector           loops and n-D vector ops
        ↓
arith, math, memref, cf         scalar and control flow
        ↓
llvm  (or gpu → nvvm/rocdl, or aie)   target
```

## Core concepts
- **func**: functions, calls, returns.
- **arith / math**: integer and float arithmetic, comparisons, casts; `math` holds exp, tanh and others.
- **scf**: structured `for`, `while`, `if`, `forall`; regions, not branches. **cf**: unstructured branches (after scf is lowered).
- **affine**: loops and loads whose bounds and indices are affine in loop variables and symbols; enables exact dependence analysis and polyhedral transforms.
- **linalg**: `linalg.generic` with indexing maps and iterator types (parallel/reduction) plus named ops (`matmul`, `conv_2d_nhwc_hwcf`). The core of tiling and fusion.
- **tensor**: immutable values, `extract_slice`, `insert_slice`, `pad`, `expand_shape`. **memref**: buffers with shape, strided layout and memory space.
- **bufferization**: converts tensor programs to memref programs (one-shot bufferize).
- **vector**: n-D vectors, `vector.contract`, `transfer_read/write`; lowered to target SIMD.
- **gpu**, **nvgpu**, **amdgpu**, **nvvm**, **rocdl**: GPU kernels and target intrinsics.
- **llvm**: LLVM IR inside MLIR, translated to real LLVM IR at the end.
- **Front-ends:** `tosa` (stable op set for inference), `stablehlo` (from JAX/XLA), `torch` (torch-mlir). **Targets:** `aie`, `aiex` (mlir-aie), `air`.

```mlir
%C = linalg.matmul ins(%A, %B : tensor<64x64xbf16>, tensor<64x64xbf16>)
                   outs(%init : tensor<64x64xf32>) -> tensor<64x64xf32>
```

## In my work
An NPU flow typically enters at linalg (from torch-mlir or ONNX), tiles and fuses there, bufferizes, then hands per-core work to `aie` dialect ops with explicit DMAs and locks: the bottom of the staircase is target-specific instead of `llvm`.

## Across the industry
| Compiler | Entry dialect | Key middle | Exit |
|---|---|---|---|
| IREE | stablehlo, tosa, torch | linalg + flow/stream/hal | llvm, SPIR-V, ROCm, CUDA |
| Triton | tt, ttg | triton_gpu layouts | llvm → PTX/AMDGCN |
| mlir-aie / AIR | linalg | air | aie → AIE ELF + CDO |
| torch-mlir | torch | linalg / tosa / stablehlo | hands off to others |

## Gotchas
- `affine` is strict: one non-affine index pushes the loop to `scf`.
- `tensor` ops have no memory; "in-place" only happens at bufferization.
- Named linalg ops and `linalg.generic` are equivalent; passes usually handle both via interfaces.
- Dialects evolve; check upstream docs for op names before quoting.

## Recall
- Q:: Dialect for structured loops? ;; A:: scf.
- Q:: Dialect for basic arithmetic? ;; A:: arith.
- Q:: Dialect representing LLVM IR? ;; A:: llvm.
- Q:: Front-end dialect from JAX/XLA? ;; A:: stablehlo.
- Q:: Dialect for n-D vector ops? ;; A:: vector.

## You can now…
- [ ] Name the dialect for each level from model graph to LLVM
- [ ] Explain why tiling and fusion live in linalg
- [ ] Read a linalg.matmul and say what bufferization will do to it

## References
- MLIR documentation: Dialects (mlir.llvm.org/docs/Dialects)
- MLIR Linalg rationale
- Xilinx mlir-aie and mlir-air documentation
