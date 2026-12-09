---
title: "Bufferization"
tier: core
crash: 1w
roles: [compiler]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Bufferization

> **Prereqs:** [MLIR core](01-mlir-core.md), [dialects tour](02-dialects-tour.md), [memory management](../03-os/06-memory-management.md) · **Home of:** bufferization · **Used by:** [lowering pipeline](05-lowering-pipeline.md), [graph-level optimisations](08-graph-level-optimizations.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- **Bufferization** converts tensor SSA values into memref buffers so code can run on real memory.
- **One-Shot Bufferize** analyses the whole function to decide which tensor ops can write **in place** and which need a copy.
- **Destination-passing style (DPS)**: ops take an output ("init") tensor that becomes the buffer they write into, making in-place reuse explicit.
- Conflicts (reading a value after an in-place write to it) force copies; good IR ordering avoids them.
- Function boundaries need layout choices for memref arguments and results.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *What is destination-passing style?* — Ops receive the tensor they'll write their result into (outs/init operands), so bufferization can reuse that buffer instead of allocating.
2. *When does bufferization insert a copy?* — When writing in place would overwrite a value still read later (a read-after-write conflict).
3. *Why bufferize late?* — Tensor-level IR has no aliasing, so fusion and tiling are simpler before memory is introduced.

</details>
<!-- p0:end -->

---

## Why it exists

Tensor-level IR is pleasant to optimise because tensors are values: no aliasing, no in-place mutation, every op produces a new tensor. Hardware has memory, though, and allocating a new buffer for every op would waste memory and bandwidth. Bufferization decides which tensor values become which buffers, which ops can write in place, and where copies are unavoidable. Bad bufferization silently adds copies that ruin performance.

## Mental model

Moving from a spreadsheet where every formula creates a new sheet (values) to a real office with a limited number of whiteboards (buffers). You reuse a whiteboard when nobody needs what's on it anymore; if someone still needs the old content, you must copy it first.

```
 %t1 = linalg.fill ins(%zero) outs(%init)           → write into buffer B0
 %t2 = linalg.matmul ins(%A, %B) outs(%t1)          → accumulate into B0 in place
 %t3 = tensor.insert_slice %t2 into %big[...]       → write into a subview of B1 in place
 (copy needed only if %t1 or %big were read again after being overwritten)
```

**Where the analogy breaks:** the analysis must also handle control flow, function boundaries and ops that return views (aliases) rather than new values.

## Core concepts

### 1. Tensors vs memrefs
`tensor` values are immutable SSA values; `memref`s are references to memory with shape, strides (layout) and memory space. Bufferization maps tensor values to memrefs and inserts allocations, deallocations and copies.

### 2. Destination-passing style (DPS)
Many ops take an **init/outs** operand: the tensor whose buffer they will write into (`linalg.matmul ... outs(%C)`, `tensor.insert_slice ... into %dest`). DPS makes "write into this buffer" explicit, so bufferization can reuse the destination's buffer instead of allocating.

### 3. One-Shot Bufferize
A whole-function (or whole-module) analysis that decides, for each operand use, whether writing in place is safe. A write is unsafe if the original value is still read afterwards (a read-after-write conflict) or if the buffer aliases something that must not change (e.g. a function argument marked read-only). Unsafe in-place writes become copies into new allocations.

### 4. Ops that alias
`tensor.extract_slice` becomes a `memref.subview` (a view, no copy); `tensor.insert_slice` writes into a subview of the destination. Keeping extract/insert pairs matched lets tiled loops update a big buffer in place.

### 5. Function boundaries and deallocation
Function arguments and results need layout choices (fully dynamic strides vs identity layouts), and allocated buffers must be freed: the ownership-based deallocation pass inserts deallocations or relies on the target's allocator.

### Running example
Tiled GEMM: the loop over output tiles extracts a C slice, runs `linalg.matmul` with `outs(%slice)`, and inserts the result back. With DPS and matched extract/insert, One-Shot Bufferize turns this into in-place accumulation into subviews of the C buffer: zero copies. Reading the original C after the loop (e.g. for a residual add of the old value) would force a copy.

> Syntax note: MLIR's textual syntax and pass names change between releases; examples follow recent upstream and should be checked against the version you build.

### 🔬 P2: Bufferization details
Empty-tensor elimination (`tensor.empty` becoming the final destination), bufferization of `scf` loops with iter_args (yield must match the init buffer to stay in place), memory spaces for scratchpads (allocating in tile-local or shared memory), and custom op support via `BufferizableOpInterface`.

## In my work

Prompts:
- How do memory spaces in memrefs map onto AIE memories (DDR, memory tile, tile-local), and who decides which buffer goes where?
- Show a tensor-level pattern that would cause an unwanted copy and how to rewrite it.

## Across the industry

| | MLIR One-Shot Bufferize | XLA | TVM | Triton |
|---|---|---|---|---|
| Buffer assignment | DPS + in-place analysis | buffer assignment with liveness | memory planning in Relax | implicit inside a kernel (registers/shared) |
| Aliasing control | subviews, read-only args | input/output aliasing config | storage rewrite | not exposed |

## Gotchas

- **Reading a tensor after an op writes "into" it** forces a copy.
- **Mismatched `scf.for` iter_args and yields** make loops allocate each iteration.
- **Bufferizing before tiling and fusion** makes those transformations harder.
- **Dynamic layouts at function boundaries** can hide vectorisation opportunities.

## Recall
- Q:: Pass name for whole-program bufferization? ;; A:: one-shot-bufferize.
- Q:: What does an in-place write mean? ;; A:: Reusing the operand's buffer for the result.
- Q:: What does DPS stand for? ;; A:: Destination-passing style.
- Q:: What produces an allocation in bufferized IR? ;; A:: memref.alloc (or alloca).
- Q:: What's the tensor equivalent of writing into part of a buffer? ;; A:: tensor.insert_slice.

## You can now…
- [ ] Explain tensors vs memrefs and what bufferization decides.
- [ ] Explain destination-passing style and why it enables in-place updates.
- [ ] Identify a read-after-write conflict that forces a copy.
- [ ] Bufferize a tiled matmul loop with no copies.

## References
- mlir.llvm.org: Bufferization documentation (One-Shot Bufferize, ownership-based deallocation).
- mlir.llvm.org: Destination-passing style discussion in the Linalg rationale.
- MLIR open design meeting talks on bufferization (LLVM YouTube channel).
