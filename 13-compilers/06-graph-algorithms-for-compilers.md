---
title: "Graph algorithms for compilers"
tier: core
crash: 1w
roles: [compiler]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Graph algorithms for compilers

> **Prereqs:** [graphs](../07-dsa/10-graphs.md), [CFG and SSA](04-cfg-and-ssa.md), [dataflow analysis](05-dataflow-analysis.md) · **Home of:** graph algorithms used inside compilers · **Used by:** [scheduling](12-instruction-scheduling.md), [register allocation](13-register-allocation.md), [graph-level optimisations](../14-mlir-ml-compilers/08-graph-level-optimizations.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- **Dominator trees** (Cooper–Harvey–Kennedy or Lengauer–Tarjan) underpin SSA construction, loop detection and code motion.
- **Natural loops** are found from back edges (an edge to a dominator).
- **Interference graphs** + colouring model register allocation; **interval graphs** model live ranges in linear scan and buffer reuse.
- **DAG scheduling**: list scheduling by priority (critical path length) for instruction and kernel scheduling.
- Topological sort, SCCs (call graphs, recursion) and shortest/longest paths appear throughout.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *How are loops found in a CFG?* — Compute dominators; a back edge n → h where h dominates n defines a natural loop with header h, containing h and the nodes that reach n without passing through h.
2. *Why model register allocation as graph colouring?* — Values live at the same time interfere and need different registers; k registers means colouring the interference graph with k colours.
3. *What priority does list scheduling use?* — Usually the critical path: the longest latency path from the instruction to the end, so long chains start first.

</details>
<!-- p0:end -->

---

## Why it exists

Compilers are graph processors: control-flow graphs, dependence graphs, interference graphs, call graphs, dataflow graphs of ML models. Knowing which classic algorithm solves which compiler problem lets you implement passes quickly, and it's a favourite interview bridge between DSA and compiler questions ("how would you schedule this DAG?", "how do you find loops?").

## Mental model

A toolkit where each tool has one main job: dominator trees find structure, topological order sequences work, colouring shares scarce resources, shortest/longest paths estimate time.

```
 Compiler problem                → graph algorithm
 find loops, place φ nodes       → dominator tree, dominance frontiers, back edges
 order operations / kernels      → topological sort, list scheduling (critical path)
 assign registers / buffers      → interference graph colouring, interval colouring
 recursion, mutually recursive fns → SCCs on the call graph
 estimate latency                → longest path in a DAG
```

**Where the analogy breaks:** many compiler problems are NP-hard (optimal colouring, optimal scheduling), so compilers use heuristics that are good, not optimal.

## Core concepts

### 1. Dominator trees and loops
Compute dominators (Cooper–Harvey–Kennedy iterative algorithm, or Lengauer–Tarjan). A **back edge** n → h with h dominating n defines a **natural loop** with header h: h plus all nodes that reach n without passing through h. Nested loops form a loop tree.

### 2. Topological order and DAG scheduling
Dependence DAGs within a basic block or among kernels are ordered topologically. **List scheduling** keeps a ready list and picks by priority, usually the **critical path** (longest latency path to the end).

### 3. Colouring for resource sharing
- **Interference graph:** nodes are values, edges connect values live at the same time; colouring with k colours = allocation to k registers. NP-hard in general; Chaitin–Briggs heuristics simplify nodes with degree < k.
- **Interval graphs:** live ranges on a line; colouring is greedy and optimal by start order (used by linear scan and buffer reuse).

### 4. Strongly connected components
Tarjan's or Kosaraju's algorithm: recursive function groups in call graphs, irreducible regions, and cycles in dataflow graphs.

### 5. Paths
Longest path in a DAG for latency estimates and pipeline bubbles; shortest paths for routing (e.g. stream routing on an AIE array is a routing problem on a grid graph).

### Running example
Scheduling the GEMM micro-kernel's operations: build the DAG of loads → FMAs → stores, compute critical-path priorities, list-schedule into VLIW slots; then build the interference graph of accumulators and inputs and colour it with the available registers.

### 🔬 P2: Harder graph problems
ILP/SAT formulations for optimal scheduling and allocation, e-graphs for equality saturation, min-cut partitioning (graph splitting across devices, recomputation vs memory in AOTAutograd), and placement/routing on spatial arrays as graph embedding.

## In my work

Prompts:
- Which graph problems does mapping a dataflow design onto the AIE array involve (placement, routing, buffer allocation)?
- How would you detect that a lock/buffer dependency graph between tiles has a cycle that will deadlock?

## Across the industry

| Problem | LLVM | ML compilers | Spatial compilers (AIE, Cerebras, FPGA) |
|---|---|---|---|
| Ordering | topological / list scheduling | kernel scheduling, streams | static schedules |
| Resource sharing | register colouring, greedy | memory planning (interval colouring) | buffer and DMA channel allocation |
| Partitioning | — | min-cut recomputation, device placement | placement and routing |

## Gotchas

- **Assuming reducible CFGs:** irreducible loops need special handling.
- **Using critical path alone** ignores resource limits; combine with resource-aware heuristics.
- **Treating colouring as solved:** spilling and splitting decide real quality.

## Recall
- Q:: What is a back edge? ;; A:: An edge whose target dominates its source.
- Q:: Liveness intervals are used by? ;; A:: Linear-scan register allocation and memory planning.
- Q:: Is optimal graph colouring easy? ;; A:: No, it's NP-hard; compilers use heuristics.
- Q:: What is the critical path in a DAG? ;; A:: The longest path by latency.
- Q:: Where do SCCs appear in compilers? ;; A:: Call graphs (recursion) and loop nests.

## You can now…
- [ ] Find natural loops from dominators and back edges.
- [ ] List-schedule a DAG by critical path.
- [ ] Explain interference vs interval graph colouring and where each is used.
- [ ] Map common compiler problems to graph algorithms.

## References
- Cooper & Torczon, *Engineering a Compiler*, chapters 9, 12, 13.
- S. Muchnick, *Advanced Compiler Design and Implementation*.
- R. Tarjan, *Depth-First Search and Linear Graph Algorithms*, 1972.
