---
title: "Control flow graphs and SSA"
tier: core
crash: 72h
roles: [compiler]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Control flow graphs and SSA

> **Prereqs:** [pipeline and LLVM IR](01-pipeline-and-llvm-ir.md), [graphs](../07-dsa/10-graphs.md) · **Home of:** CFG, dominance, SSA · **Used by:** [dataflow analysis](05-dataflow-analysis.md), [register allocation](13-register-allocation.md), [MLIR core](../14-mlir-ml-compilers/01-mlir-core.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- A **basic block** is a straight-line sequence with one entry and one exit; the **control-flow graph (CFG)** connects blocks by possible jumps.
- Block A **dominates** B if every path from entry to B passes through A. The **dominance frontier** of A is where A's dominance ends: the first blocks reached that A doesn't strictly dominate.
- **SSA**: every variable is assigned exactly once. Where control flow merges, a **φ (phi)** node selects the value from the predecessor that was taken.
- Minimal SSA places φ nodes at the iterated dominance frontiers of each variable's definitions (Cytron et al.); pruned SSA skips dead ones using liveness.
- SSA makes def–use chains explicit, which makes constant propagation, DCE, GVN and register allocation simpler. Leaving SSA inserts copies (watch the lost-copy and swap problems).

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *What is a phi node?* — An instruction at the start of a merge block that picks one of its operands depending on which predecessor control came from, so each variable still has a single definition.
2. *Why are phi nodes placed at dominance frontiers?* — A definition in block A reaches every block A dominates unchanged. At the frontier, paths from outside A's region merge with paths through A, so two different definitions can meet: exactly where a φ is needed.
3. *Why do compilers use SSA?* — Each use has one reaching definition, so dataflow facts attach to values instead of variables, analyses become sparse and fast, and many optimisations become simple rewrites.

</details>
<!-- p0:end -->

---

## Why it exists

Optimisations need to know, for each use of a variable, which definitions could reach it. With variables assigned many times across branches, that's expensive to compute and track. Static single assignment (SSA) form gives every value exactly one definition and makes merges explicit, so def-use information is free and many optimisations become simple. Nearly every modern compiler IR (LLVM, MLIR, GCC's GIMPLE, JIT compilers) is in SSA form.

## Mental model

Version-controlled variables. Instead of overwriting `x`, each assignment creates `x1`, `x2`, … At a point where two histories merge (after an if/else), a φ ("phi") picks the right version depending on which branch you came from.

```
      entry: x1 = 1
          │
      if (c)
       /     \
  x2 = 2    x3 = 3
       \     /
   merge: x4 = φ(x2, x3)     ← phi at the merge (a dominance-frontier block)
          use(x4)
```

**Where the analogy breaks:** φ nodes aren't real instructions; to generate code, they're replaced by copies on the incoming edges.

## Core concepts

### 1. Basic blocks and the CFG
A basic block is a maximal straight-line sequence with one entry and one exit. The control-flow graph links blocks by possible jumps. Loops appear as cycles; their headers are found via back edges.

### 2. Dominance
A **dominates** B if every path from entry to B passes through A. The **immediate dominator** of B is the closest strict dominator; these form the **dominator tree**. The **dominance frontier** of A is the set of blocks where A's dominance ends: blocks with a predecessor A dominates, which A itself doesn't strictly dominate.

### 3. SSA construction (Cytron et al.)
1. For each variable, place φ nodes at the **iterated dominance frontier** of its definition blocks (minimal SSA).
2. **Rename** by walking the dominator tree with a stack of current versions per variable.
**Pruned SSA** uses liveness to skip φs for dead variables. LLVM's mem2reg does this for promotable stack slots.

### 4. Why SSA helps
Each use has one reaching definition, so constant propagation (sparse conditional constant propagation), dead code elimination, GVN and many loop analyses become linear-ish walks over def-use chains. Register allocation on SSA has nice properties (chordal interference graphs).

### 5. Leaving SSA
Replace each φ with copies at the end of predecessor blocks. Pitfalls: the **lost-copy** problem (needs splitting critical edges) and the **swap** problem (parallel copies). Register allocation's coalescing removes most copies.

### Running example
In the GEMM inner loop, the accumulator becomes `acc = φ(0, acc.next)` at the loop header and the induction variable `k = φ(0, k.next)`. Every optimisation that reasons about the loop (vectorisation, unrolling, LICM) starts from these φs.

### 🔬 P2: Variants and algorithms
Lengauer–Tarjan vs Cooper–Harvey–Kennedy dominators, SSA on memory (MemorySSA), gated SSA and SSI, and MLIR's block arguments as an equivalent to φ nodes.

## In my work

Prompts:
- In MLIR, `scf.for` iter_args and block arguments replace φ nodes. Rewrite the GEMM accumulator example in that form.
- Why do VLIW schedulers care about SSA-based dependence information?

## Across the industry

| | LLVM | GCC | MLIR | JITs (V8, HotSpot) |
|---|---|---|---|---|
| SSA form | yes, φ instructions | GIMPLE SSA | block arguments | sea-of-nodes / SSA graphs |
| Memory SSA | MemorySSA analysis | virtual operands | — | memory effects in graph |

## Gotchas

- **Placing φs everywhere** (maximal SSA) bloats IR; use dominance frontiers.
- **Forgetting critical-edge splitting** when leaving SSA.
- **Assuming SSA covers memory:** loads and stores still need alias analysis.

## Recall
- Q:: Define a basic block. ;; A:: A maximal straight-line sequence of instructions with one entry at the top and one exit at the bottom.
- Q:: Define dominance. ;; A:: A dominates B if every path from the entry to B goes through A.
- Q:: What is an immediate dominator? ;; A:: The closest strict dominator of a block; the immediate dominators form the dominator tree.
- Q:: What does pruned SSA add over minimal SSA? ;; A:: It inserts a φ only where the variable is live, avoiding dead φ nodes.
- Q:: How do you leave SSA form? ;; A:: Replace each φ with copies at the end of predecessor blocks (splitting critical edges), then coalesce copies during register allocation.
- Q:: Which classic algorithm builds the dominator tree fast in practice? ;; A:: Cooper–Harvey–Kennedy's iterative algorithm, or Lengauer–Tarjan for near-linear time.

## You can now…
- [ ] Build a CFG and dominator tree for a small function.
- [ ] Compute dominance frontiers and place φ nodes.
- [ ] Explain why SSA makes optimisations simpler.
- [ ] Explain how to leave SSA and the lost-copy problem.

## References
- R. Cytron et al., *Efficiently Computing Static Single Assignment Form and the Control Dependence Graph*, TOPLAS 1991.
- K. Cooper, T. Harvey, K. Kennedy, *A Simple, Fast Dominance Algorithm*, 2001.
- *SSA-based Compiler Design* (Rastello & Bouchez Tichadou, eds.), Springer 2022.
