---
title: "Tiling and fusion in MLIR"
tier: core
crash: 1w
roles: [compiler]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Tiling and fusion in MLIR

> **Prereqs:** [loop transformations](../13-compilers/09-loop-transformations.md), [lowering pipeline](05-lowering-pipeline.md), [tiling for kernels](../15-kernels-hpc/02-tiling-and-blocking.md) · **Home of:** MLIR tiling and fusion mechanisms · **Used by:** [graph-level optimisations](08-graph-level-optimizations.md), [MLIR-AIE](09-mlir-aie-iron-air.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Concepts come from [13/09 Loop transformations](../13-compilers/09-loop-transformations.md); this page is how MLIR does them.
- **TilingInterface** lets any op describe its iteration domain and produce a tiled version on slices.
- **Tile-and-fuse**: tile the consumer, then pull producers into the loop so intermediates are computed tile by tile (`scf.forall` / `scf.for` with `tensor.extract_slice`).
- The **Transform dialect** scripts these choices (which op, tile sizes, fusion, vectorisation) as IR, separating strategy from mechanism.
- Typical recipe: tile for parallelism (cores), tile for memory levels, fuse elementwise producers/consumers, then vectorise.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *How does tile-and-fuse work in MLIR?* — Tile the last op into loops over slices; for each operand produced by another tileable op, replace the slice of its result with a tiled computation of just that slice inside the loop.
2. *What is the Transform dialect for?* — Writing compiler strategies (tile, fuse, vectorise, map to hardware) as IR that drives transformations, so you can change strategy without rewriting C++ passes.
3. *Why fuse at the tensor level?* — Fusion on tensors is a value rewrite without aliasing worries, and keeps intermediates in tiles instead of full buffers.

</details>
<!-- p0:end -->

---

## Why it exists

Tiling and fusion are the transformations that matter most for ML performance ([concepts](../13-compilers/09-loop-transformations.md)). MLIR provides them generically: any op implementing the right interface can be tiled, producers can be fused into tiled consumers, and the strategy (which ops, which sizes, in which order) can be scripted separately from the C++ that performs it. This is how IREE, the mlir-aie flow and many vendor compilers map work onto hardware.

## Mental model

Cutting a big job into work orders. Tiling cuts the final product into pieces; fusion makes each piece's work order include making its own ingredients, instead of preparing all ingredients for the whole job in advance and storing them in the warehouse.

```
 Before:  %t = linalg.generic (relu) ins(%x)          ← whole tensor written to memory
          %y = linalg.matmul ins(%t, %w) outs(%c)
 After tile-and-fuse (tile of y):
   scf.forall (%i, %j) {
     %xs = extract_slice %x[...]      %ts = relu(%xs)        ← computed per tile, stays on-chip
     %ys = matmul ins(%ts, %ws) outs(%cs)
     insert %ys into %y[...]
   }
```

**Where the analogy breaks:** some producers can't be fused profitably: a matmul's tile needs a whole row-panel of its input, so fusing an expensive producer may recompute it many times.

## Core concepts

### 1. TilingInterface
Ops describe their iteration domain (loop ranges and types: parallel or reduction) and how to produce a tiled implementation on slices. linalg ops implement it; custom ops can too. Tiling produces loops (`scf.for` for sequential, `scf.forall` for parallel) over smaller ops on `tensor.extract_slice`s.

### 2. Producer–consumer fusion
After tiling a consumer, each operand slice it reads can be produced by a tiled version of its producer inside the loop. Works best for elementwise producers; for reductions or ops needing large input regions, fusion may require recomputation (each consumer tile recomputing overlapping input regions) or be unprofitable.

### 3. Multi-level tiling
Tile for parallelism (one tile per core or block), then tile again inside for the next memory level, then for vector size. Each level gets its own tile sizes and loop type.

### 4. The Transform dialect
Strategies are written as IR that operates on handles to payload ops: match ops, tile them, fuse producers, vectorise, map to hardware. Changing a strategy means editing a script rather than C++ passes, which suits per-target tuning and experimentation.
```mlir
// conceptual; exact op names and signatures vary by MLIR version
%mm = transform.structured.match ops{["linalg.matmul"]} in %root
%tiled, %loops = transform.structured.tile_using_forall %mm tile_sizes [32, 32]
transform.structured.fuse_into_containing_op %producer into %loops
```

### 5. Padding and packing
Tiles that don't divide sizes are padded (`tensor.pad`) or handled with masks; packing (`linalg.pack`) changes layout so tiles are contiguous ([data tiling](15-data-tiling-and-ukernels.md)).

### Running example
GEMM + bias + ReLU on tensors: tile the final elementwise op (or the matmul) with `scf.forall` 64×64; fuse the matmul and bias into the loop so each tile computes matmul → bias → ReLU in local memory; tile K inside for the next level; vectorise the innermost tile.

> Syntax note: MLIR's textual syntax and pass names change between releases; examples follow recent upstream and should be checked against the version you build.

### 🔬 P2: Advanced fusion
Fusion of reductions and softmax-like patterns (online algorithms), fusion across tiled loops (consumer fusion), loop interchange in the Transform dialect, and cost models for deciding when fusion helps.

## In my work

Prompts:
- How do tile sizes chosen in MLIR map to AIE memory capacities (memory tile vs tile-local memory)?
- When is fusing an elementwise op into an AIE matmul kernel worth the extra kernel complexity?

## Across the industry

| | MLIR (linalg + Transform) | XLA | TVM | Inductor |
|---|---|---|---|---|
| Tiling mechanism | TilingInterface | emitter-level tiling | schedule primitives (split, reorder) | loop-level IR + Triton blocks |
| Fusion | producer/consumer on tensors | heuristic fusion passes | compute_at / inline | scheduler fuses nodes |
| Strategy separated? | yes (Transform dialect) | no (heuristics) | yes (schedules) | partly (configs) |

## Gotchas

- **Fusing a producer whose tile footprint is large** causes heavy recomputation.
- **Wrong loop type:** reductions must stay sequential (`scf.for`) unless split explicitly.
- **Tile sizes that don't divide shapes** without padding or masking support.
- **Transform scripts tied to one MLIR version.**

## Recall
- Q:: Interface enabling generic tiling? ;; A:: TilingInterface.
- Q:: Loop op for parallel tiles? ;; A:: scf.forall.
- Q:: Op that takes a slice of a tensor? ;; A:: tensor.extract_slice.
- Q:: Order: tile first or fuse first? ;; A:: Tile the consumer, then fuse producers into it.
- Q:: What does the Transform dialect separate? ;; A:: Optimisation strategy from the transformation implementations.

## You can now…
- [ ] Explain TilingInterface and what tiling produces.
- [ ] Explain producer–consumer fusion and when it requires recomputation.
- [ ] Describe multi-level tiling and the Transform dialect's role.
- [ ] Plan tile-and-fuse for matmul + bias + ReLU.

## References
- mlir.llvm.org: Transform dialect tutorial.
- mlir.llvm.org: TilingInterface and Linalg transformations documentation.
- N. Vasilache et al., *Composable and Modular Code Generation in MLIR*, 2022.
