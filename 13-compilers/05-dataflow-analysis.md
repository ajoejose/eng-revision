---
title: "Dataflow analysis"
tier: core
crash: 1w
roles: [compiler]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Dataflow analysis

> **Prereqs:** [CFG and SSA](04-cfg-and-ssa.md) · **Home of:** dataflow analysis frameworks · **Used by:** [scalar optimisations](07-scalar-optimizations.md), [register allocation](13-register-allocation.md), [memory planning](../14-mlir-ml-compilers/08-graph-level-optimizations.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- **Dataflow analysis** computes facts at each program point (live variables, reaching definitions, constants) by propagating information along the CFG until nothing changes (a **fixpoint**).
- Each analysis defines a **lattice** of values, a **transfer function** per block, a **meet** (join) at merges, and a direction (forward or backward).
- **Liveness** is backward: a variable is live if it may be used later before being redefined.
- **Reaching definitions** and **constant propagation** are forward.
- A worklist algorithm converges because transfer functions are monotone on a finite-height lattice.

**Must-know numbers and formulas**
- Liveness: in[B] = use[B] ∪ (out[B] − def[B]); out[B] = ∪ in[successors].

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *How does liveness analysis work?* — Backward: out of a block is the union of live-in of its successors; live-in is uses plus live-out minus definitions; iterate until no set changes.
2. *Why does dataflow analysis terminate?* — Transfer functions are monotone and the lattice has finite height, so values can only move one way a bounded number of times.
3. *Where is liveness used?* — Register allocation (interference), dead-code elimination, and buffer reuse in memory planning.

</details>
<!-- p0:end -->

---

## Why it exists

Many optimisations need facts that hold at every program point: which variables are live, which definitions reach here, which values are constant. Dataflow analysis computes these facts systematically for any control flow, including loops, with a guarantee that it terminates and is safe (conservative). It's the theory behind liveness (for register allocation and buffer reuse), constant propagation and many verifier-style checks.

## Mental model

Rumours spreading through a building's corridors. Each room (block) changes the rumour according to its own rules (transfer function); where corridors meet, rumours are combined (meet); you keep passing them around until nobody hears anything new (fixpoint).

```
 Liveness (backward):
   out[B] = ∪ in[S] for successors S
   in[B]  = use[B] ∪ (out[B] − def[B])
 Iterate over blocks (worklist) until no set changes.
```

**Where the analogy breaks:** convergence is guaranteed mathematically only if transfer functions are monotone and the "rumour space" (lattice) has finite height.

## Core concepts

### 1. Framework ingredients
- **Domain/lattice:** the set of possible facts with an order (e.g. sets of variables, or constants with ⊤/⊥).
- **Direction:** forward (facts flow with control flow) or backward.
- **Transfer function** per block (or instruction).
- **Meet** (or join) at merge points: union for "may" analyses, intersection for "must" analyses.
- **Initial values** at entry/exit and elsewhere.

### 2. Classic analyses
| Analysis | Direction | Meet | Used for |
|---|---|---|---|
| Liveness | backward | union | register allocation, DCE, buffer reuse |
| Reaching definitions | forward | union | def-use chains (pre-SSA) |
| Available expressions | forward | intersection | CSE |
| Constant propagation | forward | lattice meet | folding |

### 3. Solving: worklist algorithm
Initialise, put all blocks on a worklist, pop a block, recompute its output, and if it changed, push its successors (forward) or predecessors (backward). Iterating in reverse post-order (forward) or post-order (backward) converges fastest.

### 4. Correctness: monotone frameworks
If transfer functions are monotone and the lattice has finite height, the iteration reaches the least (or greatest) fixpoint, which is a safe approximation of all paths (the meet-over-paths solution, exactly for distributive problems).

### 5. Sparse analyses on SSA
On SSA, facts attach to values, not program points, so analyses like sparse conditional constant propagation (SCCP) propagate along def-use edges and are much faster.

### Running example
Liveness in the GEMM micro-kernel: accumulators are live across the whole K loop; loaded A and B values are live only within an iteration. The register allocator uses exactly this to decide what fits in registers; ML memory planners use the same analysis over tensors.

### 🔬 P2: Beyond intraprocedural analyses
Interprocedural analyses (call graphs, summaries), abstract interpretation (intervals, polyhedra), MLIR's dataflow framework (sparse and dense analyses with lattices), and alias analyses as dataflow problems.

## In my work

Prompts:
- How is liveness of buffers used to decide reuse of tile-local memory or memory-tile space in an AIE design?
- Which analysis would detect that a DMA writes a buffer still being read?

## Across the industry

| | LLVM | MLIR | GCC | ML compilers |
|---|---|---|---|---|
| Framework | many hand-written analyses; MemorySSA | generic dataflow framework (sparse/dense) | dataflow framework (df) | liveness for memory planning |

## Gotchas

- **Wrong meet operator** (union vs intersection) gives unsafe results.
- **Bad initial values** (e.g. ⊤ vs ⊥) give wrong or overly conservative answers.
- **Non-monotone transfer functions** may never converge.

## Recall
- Q:: Is liveness forward or backward? ;; A:: Backward.
- Q:: Is reaching definitions forward or backward? ;; A:: Forward.
- Q:: What is a fixpoint? ;; A:: A state where another iteration changes nothing.
- Q:: What does the meet operator do? ;; A:: Combines facts at control-flow merges.
- Q:: Efficient way to iterate? ;; A:: A worklist of blocks whose inputs changed.

## You can now…
- [ ] Define a dataflow problem by lattice, direction, transfer and meet.
- [ ] Compute liveness by hand for a small CFG.
- [ ] Explain the worklist algorithm and why it terminates.
- [ ] Explain sparse analyses on SSA.

## References
- Aho, Lam, Sethi, Ullman, *Compilers: Principles, Techniques, and Tools* (2nd ed.), chapter 9.
- Cooper & Torczon, *Engineering a Compiler*, chapter 9.
- mlir.llvm.org: Data-flow Analysis documentation.
