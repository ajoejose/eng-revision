---
title: "MLIR core concepts"
tier: core
crash: 72h
roles: [compiler]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# MLIR core concepts

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** ops, regions, blocks, attributes, types, verification, why multi-level IR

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
TODO

## Mental model
TODO (one analogy + one diagram + where the analogy breaks)

## Core concepts
TODO

## In my work
TODO (public sources only. Prompts: why does XDNA do it this way? what breaks if…? why does NVIDIA differ?)

## Across the industry
TODO (one comparison table)

## Gotchas
TODO

## Recall
- Q:: Name the parts of an MLIR operation. ;; A:: Name, operands, results, attributes, regions, successors (and its location).
- Q:: What is a region? ;; A:: A list of blocks owned by an operation, e.g. a function body or a loop body.
- Q:: What is progressive lowering? ;; A:: Converting IR through a series of lower-level dialects in small steps rather than one big jump.
- Q:: What is an MLIR interface? ;; A:: A set of methods ops can implement so passes can handle any op that supports it without knowing its dialect.
- Q:: Generic vs custom op syntax? ;; A:: Generic: the uniform `"dialect.op"(...) {...} : (...) -> ...` form every op can print. Custom: a readable format the dialect defines.
- Q:: Name four common upstream dialects. ;; A:: func, arith, scf, linalg (also tensor, memref, vector, affine, llvm).

## You can now…
- [ ] TODO

## References
TODO
