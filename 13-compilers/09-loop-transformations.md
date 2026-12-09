---
title: "Loop transformations"
tier: core
crash: 1w
roles: [compiler, kernel]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Loop transformations

> **Prereqs:** [loop analysis and dependence](08-loop-analysis-and-dependence.md), [caches](../02-computer-architecture/05-caches.md) · **Home of:** loop transformations (tiling, interchange, fusion, unrolling, software pipelining, polyhedral basics) · **Used by:** [tiling and fusion in MLIR](../14-mlir-ml-compilers/07-tiling-and-fusion-in-mlir.md), [kernel tiling](../15-kernels-hpc/02-tiling-and-blocking.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- **Tiling** (blocking) splits loops into blocks that fit a memory level, raising reuse; the core ML-compiler transform.
- **Interchange** reorders loops for unit stride; **fusion** merges loops (less memory traffic); **fission** splits them (enables vectorisation or parallelism).
- **Unrolling** reduces loop overhead and exposes ILP; **software pipelining** overlaps iterations (key for VLIW like AIE).
- Legality comes from dependence analysis; profitability from cost models (cache sizes, registers, vector width).
- The **polyhedral model** represents loop nests as integer sets and affine schedules so combinations of these transforms can be found together.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Why tile a matmul loop nest?* — So the working set of each tile fits in cache or local memory, reusing each loaded element many times instead of streaming from DRAM.
2. *When does loop fusion hurt?* — When the fused body needs too many registers or cache space, or prevents vectorisation or parallelism.
3. *What is software pipelining?* — Overlapping consecutive iterations so loads, math and stores of different iterations run in the same cycles, achieving a low initiation interval.

</details>
<!-- p0:end -->

---

## Why it exists

Loops are where programs spend their time, and the order in which a loop nest visits data decides cache behaviour, vectorisation and parallelism. Loop transformations reorder and restructure iterations without changing results. They are the main tools of ML compilers, which mostly compile loop nests over tensors.

## Mental model

Organising how you walk through a warehouse. Interchange changes aisle-first vs shelf-first; tiling splits the warehouse into zones you finish one at a time; fusion lets you pick items for two orders in one walk; unrolling picks several items per stop; software pipelining starts walking to the next stop before finishing packing at the current one.

```
 original:              tiled (T×T), interchanged:
 for i                  for ii step T
   for j                  for kk step T
     for k                  for jj step T
       C[i][j] +=             for i in ii..ii+T
         A[i][k]*B[k][j]        for k in kk..kk+T
                                  for j in jj..jj+T     ← unit stride, vectorisable
                                    C[i][j] += A[i][k]*B[k][j]
```

**Where the analogy breaks:** the compiler must prove each reorder legal from dependences ([previous page](08-loop-analysis-and-dependence.md)) and must estimate profitability with cost models.

## Core concepts

### 1. Interchange
Swap loop order to make the innermost loop walk memory contiguously or to move parallel loops outward. Legal when transformed dependence vectors stay lexicographically positive.

### 2. Tiling (blocking / strip-mining + interchange)
Split loops into tile loops and point loops so the working set of the inner loops fits a memory level. Strip-mining alone splits one loop; tiling combines strip-mining of several loops with interchange.

### 3. Fusion and fission (distribution)
**Fusion** merges adjacent loops over the same space so data produced by one is consumed while still in cache or registers. **Fission** splits a loop body into separate loops, e.g. to isolate a vectorisable part or reduce register pressure.

### 4. Unrolling and unroll-and-jam
Unrolling replicates the body to reduce loop overhead and expose ILP. **Unroll-and-jam** unrolls an outer loop and fuses the copies of the inner loop, creating register blocking (it's how micro-kernels emerge from loop nests).

### 5. Software pipelining
Overlap iterations: start loads for iteration i+1 while computing iteration i. **Modulo scheduling** finds the minimum initiation interval ([instruction scheduling](12-instruction-scheduling.md)). Essential on VLIW machines.

### 6. Other transformations
Skewing (makes wavefront parallelism legal), loop peeling (remove edge cases), unswitching (hoist invariant conditions), loop versioning (runtime checks).

### 7. The polyhedral model
Represents each statement's iterations as an integer set (polyhedron), dependences as relations, and a schedule as an affine function. Tools (ISL, Pluto) search for schedules combining interchange, skewing, tiling and fusion that respect dependences and optimise locality and parallelism. Powerful for affine loop nests; limited by compile time and non-affine code.

### Running example
The GEMM loop nest above: interchange i-j-k to i-k-j (unit stride), tile all three loops for cache, unroll-and-jam i and j for a register block, vectorise j, and software-pipeline the k loop. That sequence is the [GEMM ladder](../15-kernels-hpc/12-gemm-naive-to-peak.md) expressed as compiler transformations.

### 🔬 P2: Polyhedral scheduling in depth
Pluto's cost function (minimise dependence distances for locality, find outer parallel loops), tiling hyperplanes, ISL schedule trees, and why ML compilers often use simpler structured approaches (linalg tiling) instead.

## In my work

Prompts:
- Which of these transformations does the AIE flow apply automatically, and which are expressed by hand in kernel code or design structure?
- Why is software pipelining more important for AIE than for an out-of-order CPU?

## Across the industry

| | LLVM | GCC | MLIR | TVM | Polly |
|---|---|---|---|---|---|
| Interchange / tiling | LoopInterchange, limited tiling | graphite (polyhedral) | linalg/affine tiling, Transform dialect | schedule primitives | polyhedral |
| Unroll-and-jam | yes | yes | yes | yes | yes |
| Software pipelining | MachinePipeliner (some targets) | modulo scheduling (some targets) | pipelining utilities | via codegen | — |

## Gotchas

- **Fusing loops that then exceed register or cache capacity.**
- **Tiling with sizes that don't divide bounds** without remainder handling.
- **Interchanging a loop with a reduction** in floating point changes results unless allowed.

## Recall
- Q:: What does loop interchange change? ;; A:: The nesting order of loops.
- Q:: Fusion vs fission? ;; A:: Merging loops vs splitting one loop into several.
- Q:: Main benefit of unrolling? ;; A:: Less loop overhead and more independent instructions.
- Q:: What does the polyhedral model represent? ;; A:: Iteration domains and dependences as integer polyhedra with affine schedules.
- Q:: Where does tiling legality come from? ;; A:: Dependence analysis.

## You can now…
- [ ] Explain interchange, tiling, fusion, fission, unrolling and unroll-and-jam.
- [ ] Explain software pipelining and why VLIW targets need it.
- [ ] Describe the polyhedral model at a high level.
- [ ] Express the GEMM optimisation ladder as a sequence of loop transformations.

## References
- R. Allen, K. Kennedy, *Optimizing Compilers for Modern Architectures*, chapters 8–9.
- U. Bondhugula et al., *A Practical Automatic Polyhedral Parallelizer and Locality Optimizer* (Pluto), PLDI 2008.
- M. Lam, E. Rothberg, M. Wolf, *The Cache Performance and Optimizations of Blocked Algorithms*, ASPLOS 1991.
