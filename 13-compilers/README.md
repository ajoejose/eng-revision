# Compilers

Part C — The ML domain · home of: SSA, compiler graph algorithms, loop transformations (tiling, fusion)

| # | Page | Tier | Crash path | Covers |
|---|---|---|---|---|
| 01 | [Compiler pipeline and LLVM IR](01-pipeline-and-llvm-ir.md) | core | 1w | front end, middle end, back end; LLVM IR as a concrete anchor |
| 02 | [Front ends](02-frontend.md) | brief | none | lexing, parsing, ASTs, semantic analysis |
| 03 | [IR design](03-ir-design.md) | brief | 4w | trees vs linear vs graph IRs, levels of abstraction |
| 04 | [Control flow graphs and SSA](04-cfg-and-ssa.md) | core | 72h | basic blocks, CFG, SSA construction with dominance frontiers, phi nodes, out-of-SSA |
| 05 | [Dataflow analysis](05-dataflow-analysis.md) | core | 1w | lattices, fixpoints, liveness, reaching definitions, MLIR's dataflow framework |
| 06 | [Graph algorithms for compilers](06-graph-algorithms-for-compilers.md) | core | 1w | dominator trees, liveness, interference graph colouring, DAG scheduling and critical path, interval graphs |
| 07 | [Scalar optimisations](07-scalar-optimizations.md) | core | 1w | constant propagation, DCE, CSE/GVN, LICM, inlining, SROA, alias analysis |
| 08 | [Loop analysis and dependence](08-loop-analysis-and-dependence.md) | core | 1w | loop canonical forms, SCEV, LCSSA, distance and direction vectors, GCD and Banerjee tests |
| 09 | [Loop transformations](09-loop-transformations.md) | core | 1w | tiling, interchange, fusion and fission, unrolling, software pipelining, polyhedral basics |
| 10 | [Vectorisation](10-vectorization.md) | brief | 4w | loop vs SLP vectorisation, VPlan, cost models |
| 11 | [Instruction selection](11-instruction-selection.md) | brief | 4w | SelectionDAG, GlobalISel, pattern matching |
| 12 | [Instruction scheduling](12-instruction-scheduling.md) | core | 1w | list scheduling, VLIW slot packing, modulo scheduling (II, MRT) |
| 13 | [Register allocation](13-register-allocation.md) | core | 1w | graph colouring theory, linear scan, LLVM's greedy allocator, spilling, coalescing, rematerialisation |
| 14 | [LLVM in practice](14-llvm-in-practice.md) | core | 4w | pass manager, opt and llc, TableGen, an out-of-tree pass, Peano/llvm-aie |
| 15 | [JIT and AOT compilation](15-jit-and-aot.md) | brief | none | trade-offs, ORC JIT, when ML compilers JIT |
