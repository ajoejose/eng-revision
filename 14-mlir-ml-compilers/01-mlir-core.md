---
title: "MLIR core concepts"
tier: core
crash: 72h
roles: [compiler]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# MLIR core concepts

> **Prereqs:** [compiler pipeline and LLVM IR](../13-compilers/01-pipeline-and-llvm-ir.md), [CFG and SSA](../13-compilers/04-cfg-and-ssa.md), [IR design](../13-compilers/03-ir-design.md) · **Home of:** MLIR's core concepts · **Used by:** every page in this section

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- In MLIR **everything is an operation**: an op has a name, operands, results, attributes (compile-time constants), and can hold **regions**.
- A region holds **blocks**; blocks take **block arguments** instead of φ nodes. This nesting represents functions, loops and modules uniformly.
- **Dialects** group related ops, types and attributes (e.g. `linalg`, `scf`, `memref`, `vector`, `llvm`). Programs mix dialects freely.
- Compilation is **progressive lowering**: rewrite high-level ops into lower-level dialects step by step, optimising at each level where the needed information still exists.
- **Traits and interfaces** let passes work generically (e.g. any op with `TilingInterface` can be tiled); every op is verified against its definition.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Why a multi-level IR for ML?* — LLVM IR has already lost tensors, loops and layouts. MLIR keeps each abstraction level, so fusion runs on tensor ops, tiling on loops, vectorisation on vectors, and only then lowers to LLVM or a target.
2. *Block arguments vs phi nodes?* — Same meaning: values flowing into a block from predecessors. MLIR passes them as arguments of the branch, which avoids special-casing φ instructions.
3. *What is a dialect?* — A namespace of ops, types and attributes with its own verification and semantics, such as `linalg` for structured tensor ops or `aie` for the AI Engine array.

</details>
<!-- p0:end -->

---

## Why it exists

ML compilers need many levels of abstraction: whole-model graphs, tensor operations, loop nests, vectors, and finally machine instructions, often for unusual hardware. Before MLIR, each project built its own IR stack (TensorFlow, XLA, TVM, vendor compilers), and LLVM IR was too low-level to carry tensors and loops. MLIR provides one infrastructure where each level is a **dialect**, all sharing the same parser, printer, pass manager, verifier and rewrite machinery. Most new ML compilers (IREE, Triton, torch-mlir, mlir-aie, many vendor NPU compilers) are built on it.

## Mental model

A shared language toolkit. Instead of every team inventing a new language from scratch, MLIR gives everyone the same grammar (operations, regions, types) and lets each team add vocabulary (dialects). Translating a program is then a sequence of rewrites from high-level vocabulary to lower-level vocabulary, all in one document.

```
 module                                  ← an op holding a region
 └── func.func @mm(...)                  ← an op holding a region (the body)
     └── block ^bb0(%A, %B, %C)          ← blocks take arguments (no phi nodes)
         ├── %0 = linalg.matmul ins(%A, %B) outs(%C)   ← op from the linalg dialect
         └── func.return %0
```

**Where the analogy breaks:** dialects aren't only vocabulary; they also bring semantics, verification rules and transformations that the rest of the system can use through interfaces.

## Core concepts

### 1. Operations
Everything is an operation: functions, loops, arithmetic, hardware configuration. An op has a name (`dialect.opname`), operands (SSA values), results, **attributes** (compile-time constants like shapes or tile sizes), optional **regions**, successors (for branches), and a source location.

### 2. Regions and blocks
A region is a list of blocks; a block is a list of ops ending in a terminator. Blocks take **block arguments**, which replace φ nodes: values flowing into a block are passed by the branch or by the parent op. Ops with regions model functions, loops (`scf.for`), and hardware structures (an AIE core body).

```mlir
%sum = scf.for %i = %c0 to %n step %c1 iter_args(%acc = %zero) -> (f32) {
  %x = memref.load %buf[%i] : memref<?xf32>
  %next = arith.addf %acc, %x : f32
  scf.yield %next : f32
}
```

### 3. Types and attributes
Types are extensible per dialect: `tensor<128x256xf32>` (immutable value), `memref<?x64xf32>` (buffer with layout), `vector<8xf32>`, `!llvm.ptr`. Attributes carry constant data: integers, dense arrays, affine maps, layouts.

### 4. Dialects
A dialect groups ops, types and attributes with their verification. Upstream examples: `func`, `arith`, `scf`, `cf`, `affine`, `linalg`, `tensor`, `memref`, `vector`, `gpu`, `llvm`. Out-of-tree: `aie`, `ttir` (Triton), `torch`.

### 5. Traits, interfaces and verification
**Traits** mark static properties (no side effects, terminator, same operand types). **Interfaces** define methods that ops implement so generic passes can work on any dialect (tiling, memory effects, bufferization). Every op is verified against its definition; with verification on, broken IR is caught right after the pass that produced it.

### 6. Passes and progressive lowering
Passes run on ops (usually modules or functions) via the pass manager. Compilation is **progressive lowering**: rewrite high-level ops into lower dialects step by step, doing each optimisation at the level where the information it needs still exists. Lowering too early loses structure you can't recover.

### Running example
The GEMM thread at the MLIR level starts as:
```mlir
func.func @mm(%A: tensor<128x256xf32>, %B: tensor<256x64xf32>,
              %C: tensor<128x64xf32>) -> tensor<128x64xf32> {
  %0 = linalg.matmul ins(%A, %B : tensor<128x256xf32>, tensor<256x64xf32>)
                     outs(%C : tensor<128x64xf32>) -> tensor<128x64xf32>
  return %0 : tensor<128x64xf32>
}
```
[The lowering pipeline](05-lowering-pipeline.md) follows it down to loops and hardware.

> Syntax note: MLIR's textual syntax and pass names change between releases; examples follow recent upstream and should be checked against the version you build.

### 🔬 P2: Infrastructure details
Symbol tables and symbol references, the pass manager's nesting and multithreading, the dataflow analysis framework, the C and Python bindings, and the bytecode format for fast serialization.

## In my work

Prompts:
- Which dialects does the mlir-aie flow use above and below the `aie` dialect, and why does it need its own dialect?
- Give an example of information that would be lost if an AIE design were expressed directly in LLVM IR.

## Across the industry

| Project | Built on MLIR? | Main dialects |
|---|---|---|
| IREE | yes | flow, stream, hal, linalg, vector |
| Triton | yes | tt, ttg, then LLVM |
| torch-mlir | yes | torch, then linalg/tosa/stablehlo |
| OpenXLA | partly (StableHLO, MLIR passes) | stablehlo, mhlo, then XLA HLO |
| mlir-aie | yes | aie, aiex, aievec |
| TVM | no (own Relax/TensorIR) | — |

## Gotchas

- **Treating MLIR as a compiler** rather than a toolkit: you still design your own pipeline.
- **Lowering too early** (to loops or LLVM) and then trying to fuse or tile.
- **Ignoring verification failures** by disabling the verifier.
- **Version drift:** upstream APIs change often; pin the LLVM commit.

## Recall
- Q:: Name the parts of an MLIR operation. ;; A:: Name, operands, results, attributes, regions, successors (and its location).
- Q:: What is a region? ;; A:: A list of blocks owned by an operation, e.g. a function body or a loop body.
- Q:: What is progressive lowering? ;; A:: Converting IR through a series of lower-level dialects in small steps rather than one big jump.
- Q:: What is an MLIR interface? ;; A:: A set of methods ops can implement so passes can handle any op that supports it without knowing its dialect.
- Q:: Generic vs custom op syntax? ;; A:: Generic: the uniform `"dialect.op"(...) {...} : (...) -> ...` form every op can print. Custom: a readable format the dialect defines.
- Q:: Name four common upstream dialects. ;; A:: func, arith, scf, linalg (also tensor, memref, vector, affine, llvm).

## You can now…
- [ ] Name the parts of an MLIR operation and explain regions and block arguments.
- [ ] Explain dialects, traits and interfaces and why interfaces matter.
- [ ] Explain progressive lowering and why it beats lowering straight to LLVM.
- [ ] Read the linalg.matmul and scf.for examples on this page.

## References
- C. Lattner et al., *MLIR: Scaling Compiler Infrastructure for Domain Specific Computation*, CGO 2021.
- mlir.llvm.org: Language Reference, Toy tutorial.
- mlir.llvm.org: dialect documentation (linalg, scf, tensor, memref, vector).
