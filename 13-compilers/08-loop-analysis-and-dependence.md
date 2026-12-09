---
title: "Loop analysis and dependence"
tier: core
crash: 1w
roles: [compiler]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Loop analysis and dependence

> **Prereqs:** [CFG and SSA](04-cfg-and-ssa.md), [scalar optimisations](07-scalar-optimizations.md) · **Home of:** dependence analysis, SCEV · **Used by:** [loop transformations](09-loop-transformations.md), [vectorisation](10-vectorization.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Loop passes first **canonicalise**: a preheader, a single latch and exit blocks (loop-simplify), **LCSSA** form (values used outside the loop go through phis at exits).
- **SCEV** (scalar evolution) describes how values change per iteration ({start, +, step}), giving trip counts and address patterns.
- **Dependence analysis** decides whether iterations conflict: **distance** and **direction vectors** describe dependences between iterations.
- Tests: **GCD** test and **Banerjee** test on affine subscripts; inexact results must be conservative.
- Legal transformations (interchange, vectorisation, parallelisation) must preserve all dependences.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *What is a dependence distance vector?* — For a dependence between iterations i and j of a loop nest, the vector j − i; e.g. a[i][j] = a[i−1][j] gives distance (1, 0).
2. *When is loop interchange legal?* — When no dependence's direction vector becomes lexicographically negative after swapping the loops.
3. *What does SCEV provide?* — Closed-form descriptions of induction variables and addresses, enabling trip-count computation, strength reduction and dependence analysis.

</details>
<!-- p0:end -->

---

## Why it exists

Every loop transformation (interchange, tiling, fusion, vectorisation, parallelisation) changes the order in which iterations run. It's only legal if no dependence between iterations is reversed. Dependence analysis decides which reorderings are safe, and scalar evolution describes how values change per iteration. Without them, compilers either refuse to transform loops or miscompile them.

## Mental model

Reordering a recipe's steps. Some steps depend on earlier ones (you can't ice a cake before baking it); others are independent and can be swapped or done in parallel. Dependence analysis writes down exactly which steps depend on which, so reorderings never break one.

```
 for i: for j:  a[i][j] = a[i-1][j] + 1     dependence from (i-1, j) to (i, j)
                                             distance vector (1, 0), direction (<, =)
   interchange (j outer, i inner)?  direction becomes (=, <): still lexicographically positive → legal
 for i: for j:  a[i][j] = a[i-1][j+1]       distance (1, −1), direction (<, >)
   interchange → (>, <): negative → illegal
```

**Where the analogy breaks:** compilers analyse array subscripts symbolically and often can't decide, so they must assume a dependence exists (conservative).

## Core concepts

### 1. Loop canonical forms
Before analysis, loops are normalised: a single **preheader**, a single **latch** (back-edge source), dedicated **exit blocks** (loop-simplify), and **LCSSA** (values defined in the loop and used outside pass through φ nodes at exits). These make transformations simpler and safer.

### 2. Scalar evolution (SCEV)
Represents induction variables and expressions as recurrences: `{start, +, step}` (e.g. `i` = {0, +, 1}, address = {base, +, 4}). Gives trip counts, strides, and allows strength reduction and dependence testing on addresses.

### 3. Dependence types
Flow (read after write, true dependence), anti (write after read), output (write after write); plus input (read after read, which doesn't constrain order). Loop-carried dependences cross iterations; loop-independent ones occur within one iteration.

### 4. Distance and direction vectors
For a dependence from iteration vector I to J in a loop nest, the **distance** is J − I; the **direction** records the sign per loop (<, =, >). A transformation is legal if every dependence's transformed vector stays lexicographically positive.

### 5. Dependence tests
For affine subscripts, tests decide whether two accesses can touch the same element: **ZIV/SIV/MIV** classifications, the **GCD test** (integer solution exists only if gcd of coefficients divides the constant difference), **Banerjee** bounds, and exact polyhedral tests (Omega, ISL). Non-affine or unknown subscripts → assume dependence.

### Running example
GEMM's `C[i][j] += A[i][k] * B[k][j]` has a dependence only on C carried by the k loop (reduction); i and j loops are fully parallel. That's why compilers can tile and interchange i, j, k freely (treating the k reduction as reassociable for integers, or with fast-math for floats).

### 🔬 P2: Precise and symbolic analysis
Polyhedral dependence analysis with ISL, symbolic trip counts and runtime checks (versioning loops on aliasing or size conditions), and dependence analysis for SIMT/GPU kernels.

## In my work

Prompts:
- Which dependences in an AIE kernel's inner loop limit software pipelining (recurrences on accumulators), and how are multiple accumulators used to break them?
- When do you need runtime alias checks in kernel code, and how do they affect VLIW code size?

## Across the industry

| | LLVM | GCC | MLIR (affine) | Polyhedral tools |
|---|---|---|---|---|
| Induction analysis | ScalarEvolution | SCEV (scev) | affine maps | parametric integer sets |
| Dependence analysis | DependenceAnalysis, LoopAccessAnalysis | data-dependence analysis | affine dependence analysis | ISL / Omega |

## Gotchas

- **Treating floating-point reductions as reorderable** without permission (changes results).
- **Ignoring loop-carried scalars** (accumulators are dependences too).
- **Assuming symbolic bounds are positive** when they might not be.

## Recall
- Q:: What is LCSSA? ;; A:: Loop-closed SSA: values defined in a loop and used outside pass through phi nodes at the loop exits.
- Q:: What does the GCD test check? ;; A:: Whether a linear equation from two subscripts can have integer solutions.
- Q:: What is a loop-carried dependence? ;; A:: A dependence between different iterations.
- Q:: Why must dependence analysis be conservative? ;; A:: Assuming no dependence when one exists would miscompile.
- Q:: SCEV notation for i starting at 0 with step 1? ;; A:: {0, +, 1}.

## You can now…
- [ ] Explain loop canonical forms and LCSSA.
- [ ] Write SCEV recurrences for induction variables and addresses.
- [ ] Compute distance and direction vectors and decide interchange legality.
- [ ] Apply the GCD test to a simple subscript pair.

## References
- R. Allen, K. Kennedy, *Optimizing Compilers for Modern Architectures*.
- LLVM documentation: Loop Terminology, LCSSA, ScalarEvolution.
- M. Wolfe, *High Performance Compilers for Parallel Computing*.
