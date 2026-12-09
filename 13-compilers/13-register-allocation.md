---
title: "Register allocation"
tier: core
crash: 1w
roles: [compiler]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Register allocation

> **Prereqs:** [dataflow analysis](05-dataflow-analysis.md), [graph algorithms](06-graph-algorithms-for-compilers.md), [instruction scheduling](12-instruction-scheduling.md) · **Home of:** register allocation · **Used by:** [vectorisation and registers](../15-kernels-hpc/03-vectorization-and-registers.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Assign the unlimited virtual registers to the few physical ones; values that don't fit are **spilled** to memory.
- **Graph colouring** (Chaitin–Briggs): build an interference graph, colour with k registers, spill when colouring fails.
- **Linear scan** walks live intervals in order: fast, used in JITs.
- LLVM's default **greedy** allocator assigns live ranges by priority and splits them to reduce spills.
- Related: **coalescing** removes copies by merging live ranges; **rematerialisation** recomputes cheap values instead of reloading them.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *What is a spill and why is it costly?* — Storing a value to the stack and reloading it later because no register is free; it adds memory traffic in hot code.
2. *Graph colouring vs linear scan?* — Colouring gives better allocations but is slower; linear scan is fast and good enough for JITs.
3. *What is rematerialisation?* — Recomputing a cheap value (like a constant or address) where it's needed instead of spilling and reloading it.

</details>
<!-- p0:end -->

---

## Why it exists

IR has unlimited virtual registers; hardware has a few dozen. Register allocation decides which values live in which physical registers at each point and which must be spilled to memory. In hot loops (GEMM micro-kernels, AIE kernels) a few spills can cut performance dramatically, so allocation quality directly shows up in kernel speed.

## Mental model

Hotel rooms (registers) for guests (values) with known check-in and check-out times (live ranges). Guests whose stays overlap need different rooms. When there aren't enough rooms, some guests stay in a cheaper hotel down the road (memory) and must commute (spill and reload) each time they're needed.

```
 live ranges:      a ████████░░░░░░░░
                   b ░░░████████░░░░░
                   c ░░░░░░░░░████████
                   d ░░░░██████████░░░
 interference: a–b, a–d, b–d, b–c? (overlap) … colour with k registers;
 if impossible, spill the cheapest range (or split it).
```

**Where the analogy breaks:** compilers can also split a guest's stay into pieces in different rooms (live-range splitting) or recompute them instead of storing them (rematerialisation).

## Core concepts

### 1. Liveness and interference
From liveness analysis, a value is live from its definition to its last use. Two values **interfere** if they're live at the same point; interfering values need different registers.

### 2. Graph colouring (Chaitin–Briggs)
Build the interference graph; repeatedly remove nodes with degree < k (they can always be coloured), pushing them on a stack; if none remain, pick a spill candidate (cost ÷ degree heuristic); then pop and assign colours. Briggs' optimistic colouring delays spill decisions. Coalescing merges copy-related nodes to remove moves.

### 3. Linear scan
Sort live intervals by start; walk them, expiring finished intervals and assigning free registers; when none are free, spill the interval ending furthest away. Fast (good for JITs), slightly lower quality.

### 4. LLVM's greedy allocator
Processes live ranges in priority order, evicting lower-priority ranges when beneficial and **splitting** ranges (around loops, blocks) so only parts spill. Default for optimised LLVM builds; basic and PBQP allocators also exist.

### 5. Spilling, splitting, rematerialisation, coalescing
- **Spill:** store to a stack slot, reload before uses.
- **Split:** break a range so different parts get different treatment.
- **Rematerialise:** recompute cheap values (constants, addresses) instead of reloading.
- **Coalesce:** assign source and destination of a copy to the same register, deleting the copy.

### 6. Register classes and constraints
Vector vs scalar registers, accumulator registers (AIE), register pairs, fixed registers for calling conventions and special instructions all constrain allocation.

### Running example
A 6×16 AVX2 micro-kernel needs 12 accumulator registers + 2 B vectors + 1 broadcast = 15 of 16 ymm registers. Unrolling further or adding an epilogue value pushes it past 16 and the allocator must spill an accumulator inside the k loop: a load and store per iteration that can halve throughput. On AIE, the accumulator register file plays the same role for matrix blocks.

### 🔬 P2: Allocation theory and practice
SSA-based allocation (chordal graphs, colouring in linear time after spilling), PBQP formulation for irregular architectures, register pressure-aware scheduling, and allocation for GPUs where register count trades against occupancy.

## In my work

Prompts:
- How do AIE accumulator and vector register limits constrain micro-kernel block sizes?
- How do you spot spills in AIE compiler output, and what code changes remove them?

## Across the industry

| | LLVM | GCC | GPU compilers (ptxas) | JITs |
|---|---|---|---|---|
| Main allocator | greedy (with splitting) | IRA/LRA (graph colouring based) | proprietary, occupancy-aware | linear scan variants |

## Gotchas

- **Unrolling until spills appear** in hot loops.
- **Ignoring register classes** (accumulators vs vectors) when sizing blocks.
- **Assuming copies are free**: uncoalesced moves cost slots on VLIW machines.

## Recall
- Q:: What makes two values interfere? ;; A:: They're live at the same time.
- Q:: LLVM's default allocator? ;; A:: Greedy.
- Q:: What does coalescing do? ;; A:: Merges live ranges connected by a copy so the copy disappears.
- Q:: What is register pressure? ;; A:: How many values are live at once compared with available registers.
- Q:: Why split live ranges? ;; A:: So only part of a range spills.

## You can now…
- [ ] Explain interference and build an interference graph from live ranges.
- [ ] Explain Chaitin–Briggs colouring and linear scan.
- [ ] Explain spilling, splitting, rematerialisation and coalescing.
- [ ] Size a micro-kernel to avoid spills.

## References
- G. Chaitin, *Register Allocation & Spilling via Graph Coloring*, 1982; P. Briggs et al., *Improvements to Graph Coloring Register Allocation*, TOPLAS 1994.
- M. Poletto, V. Sarkar, *Linear Scan Register Allocation*, TOPLAS 1999.
- LLVM documentation: The LLVM Target-Independent Code Generator (register allocation).
