---
title: "MLIR-AIE, IRON and AIR"
tier: core
crash: 72h
roles: [compiler]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# MLIR-AIE, IRON and AIR

> **Prereqs:** [AIE architecture](../11-accelerators/04-aie-architecture.md), [AIE programming](../12-parallel-programming/07-aie-programming.md), [lowering pipeline](05-lowering-pipeline.md) · **Home of:** the public MLIR-AIE toolchain · **Used by:** [XDNA](../11-accelerators/05-xdna-npu.md), portfolio work

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- **mlir-aie** is AMD's open-source MLIR toolchain for the AI Engine: the `aie` dialect describes tiles, buffers, locks, DMAs and stream routes explicitly.
- **ObjectFIFO** is the key abstraction: a producer/consumer FIFO between tiles that the compiler lowers into buffers, locks and DMA programs, giving double buffering automatically.
- **IRON** is a Python API on top of mlir-aie for writing designs: place workers, connect ObjectFIFOs, and call compute kernels.
- **AIR** (mlir-air) works at a higher level: it lowers tiled linalg with asynchronous "herds" of tiles and data movement onto the array.
- Per-core kernels are compiled with **Peano (llvm-aie)**, an open LLVM back end, or AMD's proprietary AIE compiler; the host side runs through **XRT**.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *What does an ObjectFIFO abstract away?* — The buffers, locks and DMA descriptors needed to move data between a producer and consumers, including multi-buffering depth and broadcast; you declare the FIFO and acquire/release objects.
2. *IRON vs AIR?* — IRON: you place compute and connect data movement explicitly, close to the hardware. AIR: a compiler path from higher-level tiled linalg/async code that decides more of the mapping for you: `air.launch` → `air.segment` (memory tiles, L2) → `air.herd` (compute tiles, L1), with `air.channel` put/get and async tokens.
3. *How would a matmul map onto the array?* — Split the output into tiles across compute tiles (rows and columns), stream A and B tiles through memory tiles that broadcast shared operands, accumulate per tile (optionally over cascade), and double-buffer every input.

</details>
<!-- p0:end -->

---

## Why it exists

The AI Engine needs a compiler that can express its physical structure (tiles, memories, DMAs, locks, routes) and also raise the abstraction so people don't hand-write every lock. AMD's open-source **mlir-aie** does this with MLIR dialects, a Python programming layer (**IRON**), and a higher-level flow (**AIR**). Because it's public, it's the safe way to show your AIE expertise in a portfolio and in interviews.

## Mental model

Three layers of blueprints. The lowest (the `aie` dialect) is the electrician's wiring diagram: every wire and switch. The middle (ObjectFIFOs, IRON) is the architect's plan: "this room feeds that room", with wiring generated. The top (AIR from linalg) is the client's brief: "compute this", with the architect's plan derived for them.

```
 AIR / linalg (what to compute)  ─┐
 IRON Python (workers + ObjectFIFOs + runtime sequence) ─┤
                                  ↓
 aie dialect: tiles, buffers, locks, DMA BDs, stream flows, core bodies
                                  ↓
 configuration (CDO / transaction binaries) + core code via Peano (llvm-aie) or vendor compiler
                                  ↓
 XRT runtime on the host (amdxdna driver on Ryzen AI)
```

**Where the analogy breaks:** you often mix layers: a high-level design with a hand-written kernel, or low-level DMA tweaks under an IRON design.

## Core concepts

### 1. The `aie` dialect (physical level)
Ops for `aie.tile(col, row)`, `aie.buffer`, `aie.lock`, `aie.core` (region with the core's code), `aie.flow` / packet flows for stream routes, DMA ops and buffer descriptors, and shim DMA allocations. It describes exactly what the hardware will be configured to do.

### 2. ObjectFIFOs (data-movement abstraction)
`aie.objectfifo` declares a producer tile, consumer tiles, depth and element type. Cores use acquire/release on it. A lowering pass generates buffers, locks, DMA programs and routes, including broadcast to several consumers and multi-dimensional access patterns (reshaping data in flight through memory tiles).

### 3. IRON (Python programming layer)
Python APIs to declare workers (kernels placed on tiles), ObjectFIFOs between them, and a **runtime sequence** describing host-side transfers (shapes, strides of DDR buffers). It emits mlir-aie IR and drives compilation. Its API has evolved between releases; follow the current programming guide.

### 4. AIR (mlir-air)
Raises the level further: starting from tiled linalg/scf code with asynchronous constructs (herds of tiles, segments, DMA ops as async tokens), AIR lowers to mlir-aie, making more mapping decisions automatically: herds become per-core kernels, channels become DMAs, buffer descriptors and stream routes, and async tokens become lock synchronisation (mlir-air docs).

### 5. Core compilation and runtime
Core code is compiled by **Peano** (llvm-aie, open-source LLVM back end) or AMD's proprietary AIE compiler. Hosts run designs through **XRT**; on Ryzen AI the **amdxdna** driver executes them on the NPU.

### Running example: GEMM in the public flow
IRON design: memory-tile ObjectFIFOs split A and B into tiles and broadcast them across a 2-D group of compute tiles; each worker calls a vectorised matmul kernel (AIE API) accumulating its C tile; output ObjectFIFOs join results through memory tiles to the shim; the runtime sequence streams the full matrices from host buffers with appropriate strides. The repository's programming examples include matrix-multiply designs you can study and extend (portfolio material).

> Syntax note: MLIR's textual syntax and pass names change between releases; examples follow recent upstream and should be checked against the version you build.

### 🔬 P2: Deeper toolchain topics
Packet-switched flows and routing, ObjectFIFO lowering details (lock values, BD chains), trace configuration, runtime reconfiguration between kernels, and how `aievec` maps vector ops onto AIE intrinsics.

## In my work

Prompts (public material only):
- Explain the difference between expressing a design at the ObjectFIFO level and at the raw DMA/lock level, with one example where you'd drop down.
- What portfolio project could you build on the public mlir-aie examples (e.g. a fused GEMM + activation, or a softmax kernel) without touching internal code?

## Across the industry

| | mlir-aie / IRON | Triton | CUDA + CUTLASS | Tenstorrent TT-Metalium |
|---|---|---|---|---|
| Abstraction | dataflow design + kernels | block programs | threads + templates | kernels per core + data movement |
| Data movement | ObjectFIFOs → DMA + locks | implicit | explicit / TMA | explicit NoC transfers, circular buffers |
| Open source | yes | yes | CUTLASS yes, CUDA partly | yes |

## Gotchas

- **Treating ObjectFIFO depth as free:** each extra buffer costs local memory.
- **Runtime sequence strides** that don't match the design's expected layout give wrong results, not errors.
- **API drift** between mlir-aie releases; pin a version for portfolio projects.
- **Mixing internal knowledge into public work:** use only the public repository and docs.

## Recall
- Q:: What does the aie dialect describe? ;; A:: The physical design: tiles, buffers, locks, DMAs, stream switch routes and cores.
- Q:: What is Peano? ;; A:: The open-source LLVM-based compiler (llvm-aie) for AI Engine cores.
- Q:: What runtime runs the host side of an mlir-aie design? ;; A:: XRT (Xilinx Runtime), with the amdxdna driver on Ryzen AI.
- Q:: Why is ObjectFIFO depth usually 2? ;; A:: Two buffers give ping-pong: produce into one while the consumer uses the other.
- Q:: Where can you get mlir-aie? ;; A:: The public github.com/Xilinx/mlir-aie repository, with IRON programming examples.

## You can now…
- [ ] Explain the layers of the mlir-aie toolchain from AIR/IRON down to XRT.
- [ ] Explain what ObjectFIFOs generate and how acquire/release works.
- [ ] Describe a GEMM design in the public IRON flow.
- [ ] Choose a public portfolio project on mlir-aie.

## References
- github.com/Xilinx/mlir-aie: README, programming guide, IRON examples.
- github.com/Xilinx/mlir-air documentation.
- github.com/Xilinx/llvm-aie (Peano).
