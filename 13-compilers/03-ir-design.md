---
title: "IR design"
tier: brief
crash: 4w
roles: [compiler]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# IR design

> **Prereqs:** [frontend](02-frontend.md) · **Home of:** IR design · **Used by:** [CFG and SSA](04-cfg-and-ssa.md), [MLIR core](../14-mlir-ml-compilers/01-mlir-core.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- IR shapes: **trees** (ASTs), **linear** three-address code (LLVM IR), **graphs** (sea of nodes, dataflow graphs for ML).
- Levels: high-level IRs keep structure (loops, tensors) for powerful optimisation; low-level IRs are close to the machine for codegen.
- Good IRs have clear semantics, are easy to analyse (SSA), and are verifiable.
- ML compilers need several levels: graph ops, tensor ops, loops, vectors, target instructions; MLIR makes this multi-level design first-class.
- Lowering too early loses information you can't recover (e.g. a matmul becomes plain loops).

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Why not optimise ML models directly in LLVM IR?* — By then matmuls, tensors and layouts have become loops and pointers, so fusion and tiling decisions are much harder to make.
2. *Linear vs graph IR?* — Linear IR lists instructions in blocks with explicit control flow; graph IR shows dependences directly, which suits dataflow and scheduling.
3. *What makes an IR good?* — Precise semantics, the right abstraction level for its optimisations, easy analysis (SSA, explicit dependences), and verifiability.

</details>
<!-- p0:end -->

---

<!-- brief page: keep the 2-minute box plus short, complete basics. Drop sections that don't apply. -->

## Why it exists
Every optimisation is a question about the program ("are these two loads the same?", "is this loop parallel?"). The IR decides which questions are cheap to answer. A good IR makes the important ones trivial; a bad one forces you to rediscover lost structure.

## Mental model
Three shapes × many levels:
```
shape: tree (AST)  |  linear (three-address, LLVM IR)  |  graph (sea of nodes, ML graphs)
level: source → graph ops → tensor ops → loops → vectors → instructions → machine
```
Every lowering trades information for closeness to the machine. Lower as late as possible.

## Core concepts
- **Trees (AST)**: mirror the source; good for type checking and source-level transforms; awkward for dataflow.
- **Linear / three-address code**: `t3 = t1 + t2` in basic blocks forming a CFG. LLVM IR is linear SSA. Easy to walk, schedule and lower.
- **Graphs**: **sea of nodes** (HotSpot C2, V8 TurboFan historically) floats ops by dependences only, which makes code motion implicit. **ML dataflow graphs** (ONNX, FX, HLO) have tensor ops as nodes.
- **SSA**: each value defined once; use-def chains are explicit, which makes many analyses sparse and simple ([CFG and SSA](04-cfg-and-ssa.md)).
- **Regions and structure**: MLIR ops can hold regions (loops, functions, kernels as nested IR), preserving structure that a flat CFG loses.
- **Design criteria**: precise semantics (incl. UB), verifiable invariants, cheap analyses, extensibility, a textual format for testing.
- **Multi-level**: ML compilers need graph-level (fusion), tensor-level (tiling), loop-level (scheduling), vector-level and target-level IRs. MLIR lets them coexist in one module and be lowered gradually.

## In my work
In an NPU compiler, the question "can this matmul tile go to one AIE core?" is easy on `linalg.matmul` (shapes and indexing maps are explicit) and hard on lowered `scf.for` loops. That's the practical meaning of "don't lower too early": tiling and placement decisions happen on structured ops, and only then do we generate loops and DMAs.

## Across the industry
| IR | Shape | Level |
|---|---|---|
| Clang AST | tree | source |
| LLVM IR | linear SSA CFG | low, target-independent |
| GCC GIMPLE / RTL | linear | mid / low |
| HotSpot C2 | sea of nodes | JIT mid-level |
| XLA HLO, ONNX, torch FX | dataflow graph | ML graph |
| MLIR | ops + regions, any level | all levels |

## Gotchas
- An IR without precise semantics leads to optimisations that disagree about what's legal (LLVM's undef/poison history).
- Graph IRs need a scheduling step to become code.
- Multi-level doesn't mean free: every dialect boundary needs conversion and testing.

## Recall
- Q:: Three IR shapes? ;; A:: Trees, linear code, graphs.
- Q:: What does 'sea of nodes' mean? ;; A:: A graph IR where operations float, ordered only by data and control dependences.
- Q:: Why multiple IR levels? ;; A:: Each optimisation needs a certain level of information.
- Q:: Risk of lowering early? ;; A:: Losing high-level information.
- Q:: Which framework makes multi-level IR first-class? ;; A:: MLIR.

## You can now…
- [ ] Compare tree, linear and graph IRs with an example of each
- [ ] Explain why ML compilers need several IR levels
- [ ] Give a concrete example of information lost by lowering too early

## References
- Cooper and Torczon, *Engineering a Compiler*, chapter 5
- Click and Paleczny, A Simple Graph-Based Intermediate Representation (1995)
- Lattner et al., MLIR: Scaling Compiler Infrastructure for Domain Specific Computation (CGO 2021)
