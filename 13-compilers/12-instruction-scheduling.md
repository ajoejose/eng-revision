---
title: "Instruction scheduling"
tier: core
crash: 1w
roles: [compiler]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Instruction scheduling

> **Prereqs:** [pipelining](../02-computer-architecture/02-pipelining.md), [ILP and VLIW](../02-computer-architecture/04-ilp-ooo-vliw.md), [graph algorithms](06-graph-algorithms-for-compilers.md) · **Home of:** instruction scheduling, modulo scheduling · **Used by:** [AIE programming](../12-parallel-programming/07-aie-programming.md), [register allocation](13-register-allocation.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Scheduling orders instructions to hide latencies and use functional units well, respecting dependences.
- **List scheduling** fills each cycle with ready instructions chosen by priority (critical path).
- **VLIW** targets (AIE, DSPs) need the compiler to pack operations into instruction slots each cycle: scheduling decides performance directly.
- **Modulo scheduling** software-pipelines loops: find the minimum **initiation interval (II)** limited by resources (ResMII) and recurrences (RecMII), with a modulo reservation table.
- Scheduling interacts with register allocation: aggressive scheduling raises register pressure.

**Must-know numbers and formulas**
- MII = max(ResMII, RecMII); ResMII = ⌈ops per resource ÷ units⌉.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *What limits a loop's initiation interval?* — Resources (how many operations of each kind fit per cycle) and recurrences (loop-carried dependence chains' latency ÷ distance).
2. *Why does scheduling matter more on VLIW?* — There's no out-of-order hardware: idle slots in the compiler's schedule are lost cycles.
3. *How does scheduling interact with register allocation?* — Moving loads earlier hides latency but keeps more values live, which can cause spills; compilers balance the two.

</details>
<!-- p0:end -->

---

## Why it exists

Instructions have latencies and compete for functional units. On out-of-order CPUs the hardware reorders them at runtime, so compiler scheduling helps only somewhat. On in-order and VLIW processors (AIE, DSPs, many NPUs and GPUs within a warp), the compiler's schedule *is* the execution order: a poor schedule leaves slots empty and stalls on latencies. For AIE kernel work this is often the deciding factor in performance.

## Mental model

A kitchen with fixed stations (functional units) and dishes that take different cooking times (latencies). The schedule assigns each step to a station and time so no station is double-booked, no step starts before its ingredients are ready, and the meal finishes as early as possible. For a repeated recipe (a loop), you start the next batch before the current one finishes.

```
 Modulo-scheduled loop (II = 2 cycles):
 cycle:   0     1     2     3     4     5
 iter 0:  LD    LD    MAC   MAC   ST
 iter 1:              LD    LD    MAC   MAC   ST
 iter 2:                          LD    LD    MAC …
 steady state: a new iteration starts every II = 2 cycles; loads, MACs and stores of
 different iterations share each cycle (the "kernel" of the pipelined loop)
```

**Where the analogy breaks:** real machines also have register-file ports, bypass constraints and memory banks, all of which the scheduler must respect.

## Core concepts

### 1. Dependence DAG and constraints
Within a basic block, build a DAG of data dependences (with latencies) and memory/ordering dependences. A legal schedule respects every edge's latency and the machine's resource limits per cycle.

### 2. List scheduling
Each cycle, from the ready list choose instructions by priority (critical path length, number of successors, register pressure) until resources are full. Simple and effective; used by LLVM's machine schedulers.

### 3. VLIW bundle packing
Each cycle's bundle has fixed slots (e.g. two loads, one store, one vector op, scalar ops). The scheduler fills slots with independent operations; unused slots become NOPs. Code density and performance both depend on packing well.

### 4. Modulo scheduling (software pipelining)
For loops, choose an **initiation interval (II)**: a new iteration every II cycles. Lower bound MII = max(**ResMII**, **RecMII**):
- ResMII = max over resources of ⌈uses per iteration ÷ units⌉.
- RecMII = max over dependence cycles of ⌈total latency ÷ total distance⌉.
Place operations into a **modulo reservation table**; if impossible, increase II. Generate prologue, kernel and epilogue (or use rotating registers/predication).

### 5. Interaction with register allocation
Overlapping more iterations or hoisting loads raises register pressure; schedulers balance latency hiding against spills (pre-RA and post-RA scheduling passes).

### Running example
An int8 matmul inner loop with 2 vector loads, 1 MAC and pointer updates per iteration on a VLIW core with 2 load units and 1 MAC unit: ResMII = 1 (each resource used ≤ its count per cycle); if the accumulator recurrence has latency 2 and distance 1, RecMII = 2. Using two independent accumulators halves the recurrence's effect (distance 2), so II can reach 1.

### 🔬 P2: Advanced scheduling
Swing modulo scheduling, integer-linear-programming schedulers, trace and superblock scheduling, LLVM's MachinePipeliner and DFA-based packetizers for VLIW targets, and scheduling across tiles on spatial arrays (static dataflow schedules).

## In my work

Prompts:
- For a typical AIE inner loop, which bound (resource or recurrence) usually sets the II, and how do you change the kernel to lower it?
- How do you read the compiler's schedule report or assembly to confirm the achieved II?

## Across the industry

| | x86/Arm OoO | GPU | AIE / DSP (VLIW) | TPU |
|---|---|---|---|---|
| Who schedules | hardware mostly | compiler within warp + warp scheduler | compiler entirely | compiler (XLA/LLO) |
| Software pipelining | rare | in kernels (manual/Triton stages) | essential | compiler |

## Gotchas

- **Ignoring recurrences:** a single accumulator can set II regardless of resources.
- **Unrolling without enough registers** causes spills that destroy the schedule.
- **Hidden dependences** through memory (possible aliasing) block reordering.

## Recall
- Q:: What is the II? ;; A:: Cycles between starting successive loop iterations.
- Q:: What is a modulo reservation table? ;; A:: Resource usage per cycle modulo II, used to place operations.
- Q:: Priority used by list scheduling? ;; A:: Critical path length (or similar heuristics).
- Q:: What does RecMII depend on? ;; A:: Latency of loop-carried dependence cycles.
- Q:: LLVM's software pipeliner? ;; A:: MachinePipeliner.

## You can now…
- [ ] Build a dependence DAG and list-schedule it.
- [ ] Explain VLIW bundle packing.
- [ ] Compute ResMII and RecMII and explain modulo scheduling.
- [ ] Lower an inner loop's II by changing accumulators or unrolling.

## References
- B. R. Rau, *Iterative Modulo Scheduling*, MICRO 1994.
- J. Llosa et al., *Swing Modulo Scheduling*, PACT 1996.
- LLVM documentation: MachinePipeliner, Machine Scheduler.
