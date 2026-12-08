---
title: "Programming the AI Engine"
tier: core
crash: 1w
roles: [kernel, compiler]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Programming the AI Engine

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** AIE kernel API, dataflow graphs, IRON (public mlir-aie), buffer descriptors

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- An AIE program has two parts: **kernels** (C++ functions running on one tile's VLIW core, using the AIE API or intrinsics for vectors) and a **graph** that places kernels and connects them with buffers or streams.
- Kernels work on **windows/buffers** in local memory or **streams**; vector types like `aie::vector<int8, 64>` and `aie::mmul` map to the vector and matrix units.
- Data movement is explicit: DMAs with **buffer descriptors**, locks for producer/consumer handshakes, and memory tiles for staging.
- **IRON** (public, Python on mlir-aie) expresses the same: workers on tiles, **ObjectFIFOs** between them, and runtime sequences for host data transfers.
- Performance comes from keeping the VLIW slots full (pipelined inner loops, no stalls) and overlapping DMA with compute.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *What's the difference between an AIE kernel and an AIE graph?* — The kernel is the code on one core; the graph describes placement and the data connections (buffers, streams, DMAs) between kernels and the outside world.
2. *How do you know an AIE kernel is efficient?* — Check that the inner loop is software-pipelined with a low initiation interval and that vector or matrix units are busy every cycle (compiler reports, assembly, profiling).
3. *What does an ObjectFIFO give an IRON program?* — Synchronised, multi-buffered data transfer between producer and consumer tiles without writing locks and DMA descriptors by hand.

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
- Q:: What language are AIE kernels written in? ;; A:: C++ with the AIE API or intrinsics.
- Q:: What synchronises AIE buffers? ;; A:: Locks.
- Q:: Where do host transfers get described in IRON? ;; A:: In the runtime sequence.
- Q:: Which compiler builds kernels in the open flow? ;; A:: Peano (llvm-aie).
- Q:: Key performance metric for an AIE inner loop? ;; A:: Its initiation interval (II).

## You can now…
- [ ] TODO

## References
TODO
