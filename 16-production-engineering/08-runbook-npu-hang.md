---
title: "Runbook: debugging an NPU hang"
tier: brief
crash: 4w
roles: [runtime]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Runbook: debugging an NPU hang

> **Prereqs:** [AIE architecture](../11-accelerators/04-aie-architecture.md), [AIE programming](../12-parallel-programming/07-aie-programming.md) · **Home of:** NPU hang runbook · **Used by:** [accelerator debugging](../09-debugging-profiling/08-accelerator-debugging.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- 1. **Confirm the hang** vs very slow progress: timeouts, driver logs (`dmesg`), runtime error codes.
- 2. **Check synchronisation**: every lock acquire has a matching release; producers and consumers agree on buffer counts and ObjectFIFO depths.
- 3. **Check data movement**: DMA buffer-descriptor lengths, strides and chaining; transfer sizes match what kernels consume.
- 4. **Trace**: core, DMA and lock events show which tile or channel is stuck and what it's waiting for.
- 5. **Reduce**: shrink the design (one tile, one buffer) until the hang disappears, then add back.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Most common causes of an AIE/NPU hang?* — Lock acquire/release mismatches (deadlock between producer and consumer), DMA descriptors with wrong lengths so a transfer never completes, and host and device disagreeing on buffer sizes.
2. *How do you find which tile is stuck?* — Event trace or status registers: look for cores waiting on locks and DMA channels not completing.
3. *Why reduce the design?* — To isolate the failing component quickly instead of reasoning about the whole graph.

</details>
<!-- p0:end -->

---

<!-- brief page: keep the 2-minute box plus short, complete basics. Drop sections that don't apply. -->

## Why it exists
On a spatial dataflow NPU there's no hardware scheduler to time out a stuck thread: if one tile waits for a lock that's never released, the whole graph stops and the host sees a timeout. Hangs are the most common and most frustrating failure in AIE bring-up, so a fixed procedure matters.

## Mental model
A hang is a **cycle of waits** or a **missing producer**: every stuck agent (core, DMA channel) is waiting on a lock, buffer or stream that some other agent should supply.
```
core(0,2) waits lock L_in   ← DMA MM2S should release L_in after filling buffer
DMA waits on BD chain       ← BD length > data the shim ever sends
→ find the first agent whose wait can never be satisfied
```

## Core concepts
**1. Confirm.** Timeout or error code from the runtime (XRT); `dmesg` for amdxdna driver messages (timeouts, context errors); make sure it's not just very slow (smaller input finishes?).

**2. Check synchronisation.**
- Every `acquire` has a matching `release`, with matching values on AIE-ML's counting locks.
- Producer and consumer agree on buffer counts (ObjectFIFO depth) and on how many objects each iteration acquires and releases.
- Loop trip counts on core and DMA sides match (a core loop doing 9 iterations while the DMA sends 8 hangs on the last).

**3. Check data movement.**
- Buffer descriptor lengths, strides, wraps and repeat counts: total bytes per transfer equals what the consumer expects.
- BD chaining (next BD, use-next) and task completion tokens on the shim/host side.
- Stream routing: switchbox connections exist for each flow; packet IDs match for packet-switched flows.

**4. Trace.** Enable core, memory and shim tile event traces; the last events per tile show who is waiting (lock acquire stall, DMA stall on stream, core done). Lock and DMA status registers give the same picture in a snapshot.

**5. Reduce.** Shrink to one column, one core, one buffer, one iteration until the hang disappears; add pieces back to find the culprit. Simulate (aiesimulator or mlir-aie's functional tests) when hardware state is hard to read.

## In my work
The usual culprits, in order: an ObjectFIFO acquired in a loop but released outside it; a host-side runtime sequence that sends fewer bytes than the design consumes (wrong size or stride in the shim DMA); and core loops whose bounds don't match the data-movement pattern after a tiling change.

## Across the industry
| Platform | Equivalent failure | Tooling |
|---|---|---|
| GPU | deadlocked `__syncthreads` / spin-wait | compute-sanitizer synccheck, cuda-gdb |
| FPGA HLS | dataflow FIFO deadlock | co-simulation, FIFO depth analysis |
| Cerebras / dataflow | wavelet routing deadlock | vendor simulators |

## Gotchas
- A hang may leave the device in a bad state; reset the context/device before the next run, or you'll chase ghost hangs.
- Adding prints or traces can change timing and hide races.
- Hangs that depend on input size usually mean a remainder/tail mismatch.

## Recall
- Q:: First log to check on Linux? ;; A:: dmesg (driver messages).
- Q:: What must match for every lock? ;; A:: Acquire and release counts and values.
- Q:: What DMA fields cause hangs if wrong? ;; A:: Lengths, strides, chaining.
- Q:: Tool to see what a tile waits on? ;; A:: Event trace.
- Q:: Debugging approach for large designs? ;; A:: Reduce until the hang disappears.

## You can now…
- [ ] Run the five-step hang procedure on an AIE design
- [ ] Check lock, ObjectFIFO and BD consistency by hand
- [ ] Read a trace to find the first stuck agent

## References
- AMD mlir-aie documentation: ObjectFIFOs, tracing and runtime sequences
- AMD AM020 (AIE-ML architecture): locks and DMA
- Linux amdxdna driver documentation
