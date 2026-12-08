---
title: "MLIR-AIE, IRON and AIR"
tier: core
crash: 72h
roles: [compiler]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# MLIR-AIE, IRON and AIR

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** public flow from IRON/AIR to the AIE array; ObjectFIFOs; lowering to Peano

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
2. *IRON vs AIR?* — IRON: you place compute and connect data movement explicitly, close to the hardware. AIR: a compiler path from higher-level tiled linalg/async code that decides more of the mapping for you *(verify current scope)*.
3. *How would a matmul map onto the array?* — Split the output into tiles across compute tiles (rows and columns), stream A and B tiles through memory tiles that broadcast shared operands, accumulate per tile (optionally over cascade), and double-buffer every input.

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
- Q:: What does the aie dialect describe? ;; A:: The physical design: tiles, buffers, locks, DMAs, stream switch routes and cores.
- Q:: What is Peano? ;; A:: The open-source LLVM-based compiler (llvm-aie) for AI Engine cores.
- Q:: What runtime runs the host side of an mlir-aie design? ;; A:: XRT (Xilinx Runtime), with the amdxdna driver on Ryzen AI.
- Q:: Why is ObjectFIFO depth usually 2? ;; A:: Two buffers give ping-pong: produce into one while the consumer uses the other.
- Q:: Where can you get mlir-aie? ;; A:: The public github.com/Xilinx/mlir-aie repository, with IRON programming examples.

## You can now…
- [ ] TODO

## References
TODO
