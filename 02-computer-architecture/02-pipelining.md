---
title: "Pipelining"
tier: brief
crash: 4w
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Pipelining

> **Prereqs:** [ISA](01-isa.md), [digital logic](../01-foundations/02-digital-logic.md) · **Home of:** pipelining and hazards · **Used by:** [branch prediction](03-branch-prediction.md), [ILP, OoO and VLIW](04-ilp-ooo-vliw.md), [instruction scheduling](../13-compilers/12-instruction-scheduling.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Pipelining overlaps instructions like an assembly line: classic 5 stages are fetch, decode, execute, memory, write-back.
- Ideal throughput: one instruction per cycle (CPI = 1) even though each takes several cycles.
- **Hazards** break the flow: **structural** (resource conflict), **data** (needs a result not ready yet), **control** (branch target unknown).
- Fixes: **forwarding/bypassing** results between stages, **stalls** (bubbles), and branch prediction for control hazards.
- Deeper pipelines allow higher clocks but raise the cost of mispredictions and stalls.

**Must-know numbers and formulas**
- CPI = 1 + stall cycles per instruction; time = instructions × CPI ÷ frequency.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Name the three hazard types with examples.* — Structural: two instructions need one memory port. Data: an add uses a load's result next cycle. Control: the next fetch address depends on a branch.
2. *What does forwarding do?* — Sends a result directly from a later pipeline stage to an earlier one that needs it, avoiding a wait for write-back.
3. *Why not pipeline infinitely deep?* — Register overhead per stage, and more costly flushes on mispredictions and hazards.

</details>
<!-- p0:end -->

---

<!-- brief page: keep the 2-minute box plus short, complete basics. Drop sections that don't apply. -->

## Why it exists
An instruction takes several steps; doing them one instruction at a time wastes most of the hardware. Pipelining overlaps instructions so each stage is busy every cycle, raising throughput without making any single instruction faster. Software pipelining on VLIW/AIE cores applies the same idea in the compiler.

## Mental model
```
cycle:   1   2   3   4   5   6   7
i1       IF  ID  EX  MEM WB
i2           IF  ID  EX  MEM WB
i3               IF  ID  EX  MEM WB        steady state: one instruction finishes per cycle
```

## Core concepts
- **Performance equation**: time = instruction count × CPI × cycle time. Pipelining aims for CPI → 1 (or below 1 with superscalar issue).
- **Hazards**:
  - **Structural**: two instructions need the same unit (one memory port) → duplicate resources or stall.
  - **Data**: RAW (true dependence), WAR and WAW (name dependences, removed by register renaming).
  - **Control**: next PC unknown until a branch resolves.
- **Forwarding (bypassing)**: route an ALU result straight to the next instruction's input; removes most RAW stalls. **Load-use** still costs a bubble in the classic 5-stage pipeline (data arrives after MEM).
- **Stalls/bubbles**: the hardware inserts no-ops until the hazard clears; CPI = 1 + stalls per instruction.
- **Deeper pipelines**: shorter stages → higher frequency, but bigger branch-mispredict and hazard penalties and more latch overhead.
- **Latency vs throughput** of an instruction: an FMA may have 4-cycle latency but 2 per cycle throughput; dependent chains are latency-bound, independent ones throughput-bound. Multiple accumulators break the chain.
- **Software pipelining** (modulo scheduling): overlap loop iterations in the compiler; the **initiation interval (II)** is cycles between starting successive iterations; minimum II is bounded by resources and recurrences.

## In my work
AIE kernel performance is read as II: a matmul inner loop with II = 1 issues a vector MAC every cycle. Recurrence (accumulator dependence) and resource limits (load slots, register ports) raise II; the fixes (more accumulators, unrolling, changing loads) are the same as for classic pipeline hazards.

## Across the industry
| Core | Pipeline depth (approx.) | Note |
|---|---|---|
| Classic MIPS teaching model | 5 | textbook |
| Arm Cortex-M4 | 3 | microcontroller |
| Modern x86/Arm OoO cores | ~14–20 | mispredict ≈ 15–20 cycles |
| AIE / DSPs | short, VLIW, exposed latencies | compiler schedules |

## Gotchas
- A dependent reduction loop (`sum += a[i]`) runs at FP-add latency, not throughput; use several partial sums.
- Forwarding doesn't remove load-use stalls.
- Throughput numbers in instruction tables assume independent operations.

## Recall
- Q:: Five classic pipeline stages? ;; A:: Fetch, decode, execute, memory, write-back.
- Q:: What is a pipeline bubble? ;; A:: An empty slot inserted by a stall.
- Q:: Load-use hazard? ;; A:: An instruction uses a value loaded by the previous instruction, which isn't ready even with forwarding, needing a one-cycle stall.
- Q:: Performance equation? ;; A:: Time = instruction count × CPI × clock period.
- Q:: How are control hazards reduced? ;; A:: Branch prediction and speculative execution.

## You can now…
- [ ] Draw a 5-stage pipeline and point out each hazard type
- [ ] Explain forwarding, stalls and the load-use penalty
- [ ] Explain latency vs throughput and initiation interval

## References
- Patterson and Hennessy, *Computer Organization and Design*, chapter 4
- Agner Fog, Instruction tables
- Rau, Iterative Modulo Scheduling (1994)
