---
title: "The Triton compiler"
tier: brief
crash: 4w
roles: [compiler]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# The Triton compiler

> **Prereqs:** [Triton](../12-parallel-programming/05-triton.md), [MLIR core](01-mlir-core.md) · **Home of:** Triton's compiler internals · **Used by:** [PyTorch 2 compile](10-pytorch2-compile.md), [autotuning](../15-kernels-hpc/11-autotuning.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Triton kernels are Python functions traced to **Triton IR (TTIR)**, an MLIR dialect of block-level ops.
- **TritonGPU IR (TTGIR)** attaches **layouts** (how tensor elements map to threads, warps and shared memory) and applies coalescing, pipelining and MMA lowering.
- Then LLVM IR → PTX → cubin (NVIDIA) or AMDGCN (AMD).
- Recent work: **linear layouts** (a uniform algebra for layouts) and **Gluon** (a lower-level language exposing layouts and warp specialisation).
- Compiled kernels are cached per signature and config.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *What does TritonGPU IR add over Triton IR?* — Explicit layouts mapping each tensor to threads, warps and shared memory, plus GPU-specific transforms such as pipelining and tensor-core lowering.
2. *Why do layouts matter in Triton?* — They decide memory coalescing, register usage and whether data must be shuffled through shared memory between operations.
3. *What is Gluon for?* — Writing kernels with explicit control over layouts and warp-level scheduling when the default compiler choices aren't enough; it lives in `triton.experimental.gluon` and its APIs still change between releases.

</details>
<!-- p0:end -->

---

<!-- brief page: keep the 2-minute box plus short, complete basics. Drop sections that don't apply. -->

## Why it exists
Triton lets you write a block-level kernel in Python and get near-hand-tuned GPU code. The compiler does what a CUDA expert does by hand: coalescing, shared-memory staging, pipelining, tensor-core use. Since torch.compile generates Triton for GPUs, knowing its pipeline is key for anyone in ML compilers.

## Mental model
```
@triton.jit Python  →  AST  →  TTIR (tt dialect: block ops, pointers, masks)
   →  TTGIR (ttg dialect: + layouts per tensor; coalesce, pipeline, MMA, remove layout conversions)
   →  LLVM IR (+ NVVM / ROCDL)  →  PTX → cubin   |   AMDGCN → hsaco
```
The key idea is the **layout**: an attribute on each tensor saying which thread/warp/register holds each element.

## Core concepts
- **TTIR**: `tt.load`/`tt.store` with pointer tensors and masks, `tt.dot`, `tt.reduce`, `tt.make_range`; no notion of threads.
- **Layouts in TTGIR**: `blocked` (elements spread across threads for coalesced access), `mma` / `nvidia_mma` (tensor-core fragment layout), `dot_operand`, `shared` (with swizzling to avoid bank conflicts), `slice`.
- **Key passes**: coalescing; assigning MMA layouts to dots; **pipelining** (`num_stages` multi-buffers loads with async copies); `remove-layout-conversions` (convert_layout is costly: it goes through shared memory); warp specialisation on Hopper/Blackwell; TMA lowering for tensor descriptors.
- **Linear layouts**: a recent representation of layouts as linear maps over GF(2), unifying the special cases and making conversions computable.
- **Gluon** (`triton.experimental.gluon`): a lower-level language in the same stack where you choose layouts, shared-memory allocations and warp specialisation yourself; experimental, APIs change.
- **Caching and specialisation**: kernels compile per signature (dtypes, constexpr values, divisibility-by-16 hints on ints and pointers) and are cached on disk (`~/.triton/cache`).
- **Debugging**: `MLIR_ENABLE_DUMP=1` dumps IR after each pass; `TRITON_INTERPRET=1` runs kernels in a NumPy interpreter.

## In my work
Triton shows what a tile-level abstraction can automate on GPUs. For NPUs the same split applies (user writes tiles, compiler decides distribution and data movement), and several groups have ported Triton to non-GPU targets (e.g. Meta's MTIA and Huawei's Ascend), replacing TTGIR layouts with the target's own mapping.

## Across the industry
| Stack | Tile-level IR | Layout handling |
|---|---|---|
| Triton | TTIR → TTGIR | layout attributes, linear layouts |
| CUTLASS / CuTe | C++ templates | CuTe layouts (shape:stride algebra) |
| Pallas (JAX) | block specs → Mosaic | compiler-chosen for TPU |
| IREE | linalg on tensors | encodings + data tiling |

## Gotchas
- Unexpected `convert_layout` ops in TTGIR are a common source of slowness.
- Too many `num_stages` run out of shared memory and fail or spill.
- Integer args specialise on divisibility by 16; passing odd sizes compiles a new, slower variant.
- Gluon and internal IR details change between releases; pin the version.

## Recall
- Q:: Triton IR levels in order? ;; A:: TTIR, TTGIR, LLVM IR, PTX or AMDGCN.
- Q:: Is Triton built on MLIR? ;; A:: Yes.
- Q:: What does the pipeliner do? ;; A:: Multi-buffers loads across loop iterations (num_stages).
- Q:: Where are compiled kernels stored? ;; A:: A local cache keyed by kernel signature and config.
- Q:: What does an MMA layout describe? ;; A:: How tensor-core operands and results are distributed across threads.

## You can now…
- [ ] List Triton's IR levels and the main TTGIR passes
- [ ] Explain what a layout is and why layout conversions cost time
- [ ] Dump and read Triton IR for a kernel

## References
- Tillet et al., Triton: An Intermediate Language and Compiler for Tiled Neural Network Computations (MAPL 2019)
- triton-lang.org documentation (incl. Gluon)
- Linear Layouts paper (Triton team, 2025)
