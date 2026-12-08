---
title: "High-level synthesis"
tier: brief
crash: none
roles: [kernel]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# High-level synthesis

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** HLS pragmas: pipeline, unroll, array partition, dataflow; initiation interval

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- **High-level synthesis (HLS)** compiles C/C++ into FPGA hardware: loops become pipelines, arrays become memories.
- `#pragma HLS PIPELINE II=1` aims to start a new loop iteration every cycle (**initiation interval**, II).
- `UNROLL` replicates loop bodies for parallelism; `ARRAY_PARTITION` splits arrays across memories so many elements can be read per cycle.
- `DATAFLOW` runs functions as concurrent stages connected by FIFOs.
- II is limited by memory ports, loop-carried dependences and resources; read the synthesis report.

**Must-know numbers and formulas**
- Latency ≈ (trip count − 1) × II + pipeline depth.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *What is the initiation interval?* — The number of cycles between starting successive loop iterations in a pipeline; II = 1 is full throughput.
2. *Why might II = 1 fail?* — Too few memory ports for the array accesses, or a loop-carried dependence (e.g. an accumulator with multi-cycle latency).
3. *What does DATAFLOW do?* — Turns sequential functions into concurrently running stages with FIFOs between them.

</details>
<!-- p0:end -->

---

<!-- brief page: keep the 2-minute box plus short, complete basics. Drop sections that don't apply. -->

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
- Q:: What does UNROLL do in HLS? ;; A:: Replicates loop body hardware to process several iterations at once.
- Q:: Why partition arrays? ;; A:: To get more memory ports so more elements can be accessed per cycle.
- Q:: What limits II from a reduction? ;; A:: The adder's latency creating a loop-carried dependence.
- Q:: Where do you check achieved II? ;; A:: The HLS synthesis report.
- Q:: How is HLS related to AIE work? ;; A:: Both use dataflow thinking; on Versal, PL kernels written in HLS often feed or post-process AI Engine graphs.

## You can now…
- [ ] TODO

## References
TODO
