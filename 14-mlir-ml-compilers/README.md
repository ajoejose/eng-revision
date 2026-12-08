# MLIR and ML compilers

Part C — The ML domain · home of: MLIR, bufferization, ML graph optimisations

| # | Page | Tier | Crash path | Covers |
|---|---|---|---|---|
| 01 | [MLIR core concepts](01-mlir-core.md) | core | 72h | ops, regions, blocks, attributes, types, verification, why multi-level IR |
| 02 | [A tour of dialects](02-dialects-tour.md) | brief | 1w | func, arith, scf, affine, linalg, tensor, memref, vector, gpu, tosa, stablehlo |
| 03 | [ODS, interfaces and traits](03-ods-interfaces-traits.md) | brief | 4w | defining ops in TableGen, interfaces, traits |
| 04 | [Rewriting and dialect conversion](04-rewriting-and-conversion.md) | core | 1w | greedy pattern driver, dialect conversion and legality, type converters, PDLL |
| 05 | [The lowering pipeline](05-lowering-pipeline.md) | core | 72h | graph → tensor → buffer → loops → vector → LLVM or target; trace one linalg.matmul |
| 06 | [Bufferization](06-bufferization.md) | core | 1w | one-shot bufferization, in-place analysis, destination-passing style |
| 07 | [Tiling and fusion in MLIR](07-tiling-and-fusion-in-mlir.md) | core | 1w | TilingInterface, producer–consumer fusion, the Transform dialect (links 13/09) |
| 08 | [Graph-level optimisations](08-graph-level-optimizations.md) | core | 1w | operator fusion, layout propagation, constant folding, memory planning |
| 09 | [MLIR-AIE, IRON and AIR](09-mlir-aie-iron-air.md) | core | 72h | public flow from IRON/AIR to the AIE array; ObjectFIFOs; lowering to Peano |
| 10 | [PyTorch 2 compilation](10-pytorch2-compile.md) | core | 1w | Dynamo, guards, graph breaks, AOTAutograd, Inductor, custom ops, torch.export |
| 11 | [The Triton compiler](11-triton-compiler.md) | brief | 4w | Triton's MLIR pipeline, layouts, Gluon |
| 12 | [IREE, XLA and TVM](12-iree-xla-tvm.md) | brief | 4w | IREE, OpenXLA/StableHLO and sharding, TVM Relax/TensorIR/MetaSchedule (verify current status) |
| 13 | [Dynamic shapes](13-dynamic-shapes.md) | brief | 4w | symbolic shapes, bucketing, recompilation |
| 14 | [Lowering quantised models](14-quantization-lowering.md) | brief | 4w | QDQ patterns, requantisation folding (links 10/07) |
| 15 | [Data tiling and microkernels](15-data-tiling-and-ukernels.md) | brief | none | linalg.pack/unpack, encodings, microkernels in IREE |
