---
title: "ILP, out-of-order and VLIW"
tier: core
crash: 1w
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# ILP, out-of-order and VLIW

> **Prereqs:** [pipelining](02-pipelining.md), [branch prediction](03-branch-prediction.md) · **Home of:** ILP, out-of-order execution, VLIW, SMT · **Used by:** [instruction scheduling](../13-compilers/12-instruction-scheduling.md), [AIE architecture](../11-accelerators/04-aie-architecture.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- **Instruction-level parallelism (ILP)**: executing independent instructions at the same time.
- **Superscalar out-of-order (OoO)** CPUs find ILP in hardware: rename registers to remove false dependences, issue ready instructions from a window, retire in order via the reorder buffer.
- **VLIW** puts ILP discovery on the **compiler**: each long instruction bundles several operations into fixed slots. Simpler hardware, but performance depends on scheduling. The AI Engine is VLIW.
- **SMT** (hyper-threading) shares one core between threads to fill idle slots.
- Dependence chains limit ILP: accumulate into several independent registers to break them.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *OoO vs VLIW in one sentence each?* — OoO: hardware dynamically reorders instructions at runtime. VLIW: the compiler statically packs independent operations into bundles.
2. *Why does a reduction loop with one accumulator run slowly?* — Each add depends on the previous, so latency (e.g. 4 cycles) limits throughput; use several accumulators to expose ILP.
3. *Why do accelerators like AIE choose VLIW?* — Predictable workloads let the compiler schedule well, and dropping OoO hardware saves area and power for more compute.

</details>
<!-- p0:end -->

---

## Why it exists

A pipeline can at best finish one instruction per cycle. To go faster, processors execute several independent instructions at once: instruction-level parallelism (ILP). There are two ways to find it: in hardware at runtime (out-of-order superscalar CPUs) or in the compiler ahead of time (VLIW, used by the AI Engine and many DSPs). Knowing both explains why CPU code tolerates sloppy scheduling while AIE code doesn't.

## Mental model

A restaurant kitchen. An out-of-order kitchen has a manager who watches orders arrive and assigns any ready task to any free cook, even out of order, then plates dishes in the original order. A VLIW kitchen has no manager: the menu planner (compiler) writes a fixed schedule in advance saying what each cook does each minute.

```
 Out-of-order core                                  VLIW core
 fetch → decode → rename → [issue window] → units   compiler packs a bundle per cycle:
                         ↑ ready instructions        | load | load | vmac | scalar | store |
                         └ any order                 hardware executes bundles in order
 → reorder buffer → retire in program order          empty slot = NOP (lost work)
```

**Where the analogy breaks:** both still stall on long memory latencies; out-of-order hides some of it with a bigger window, VLIW relies on the compiler scheduling loads early (and on double buffering).

## Core concepts

### 1. ILP and its limits
Independent instructions can run in parallel; dependence chains can't. A reduction with one accumulator is limited by add latency (e.g. 4 cycles per add); using several accumulators exposes ILP. True data dependences, control flow and memory latency limit ILP in practice.

### 2. Superscalar out-of-order (OoO) execution
- **Register renaming** removes false dependences (write-after-read, write-after-write) by mapping architectural registers to many physical ones.
- An **issue window / reservation stations** hold instructions until operands are ready, then issue them to free units.
- The **reorder buffer** retires instructions in program order, giving precise exceptions and undoing mispredicted speculation.
- Wide cores issue 4–8+ operations per cycle with windows of hundreds of instructions.

### 3. VLIW
The compiler groups independent operations into long instruction words with fixed slots (e.g. loads, stores, vector, scalar, move). Hardware is simple (no renaming or dynamic scheduling), saving area and power for compute, but performance depends on the compiler: software pipelining, unrolling and careful register use ([instruction scheduling](../13-compilers/12-instruction-scheduling.md)). Code size grows with NOPs unless compressed.

### 4. SMT (simultaneous multithreading)
Several hardware threads share one core's units, filling slots one thread can't use (e.g. while it waits on memory). Good for throughput; can hurt per-thread performance and benchmark stability.

### 5. Why this matters for kernels
On OoO CPUs, the hardware hides some latency, but you still need independent work (multiple accumulators, unrolling). On VLIW (AIE), every stall and empty slot is visible: inner loops must be pipelined to a low initiation interval.

### Running example
The GEMM micro-kernel's FMAs: with FMA latency 4 and two FMA units, you need ≥ 8 independent accumulators to keep both units busy. An OoO CPU will overlap them automatically if they exist in the code; on AIE, the compiler must schedule loads, MACs and pointer updates into bundles so each cycle has useful work.

### 🔬 P2: Microarchitecture details
Port assignment and uop throughput tables, memory disambiguation and store-to-load forwarding, the reorder buffer and load/store queue sizes, and EPIC (Itanium) as a cautionary tale for VLIW on general-purpose code.

## In my work

Prompts:
- Why does VLIW suit AIE's predictable ML loops but fail for general-purpose code?
- When an AIE kernel's II is higher than the resource bound, what are the usual causes?

## Across the industry

| | x86 / Arm big cores | GPUs | AIE, Hexagon, TI DSPs | TPU |
|---|---|---|---|---|
| ILP source | OoO hardware | many warps + some ILP per warp | VLIW (compiler) | VLIW-like, compiler-scheduled |

## Gotchas

- **One accumulator** in reductions serialises on latency.
- **Assuming OoO hides everything:** long dependence chains still limit speed.
- **Unrolling on VLIW without enough registers** causes spills.

## Recall
- Q:: What does register renaming remove? ;; A:: False dependences (write-after-read and write-after-write).
- Q:: What is a reorder buffer for? ;; A:: Retiring instructions in program order so exceptions are precise.
- Q:: Who schedules instructions on a VLIW machine? ;; A:: The compiler.
- Q:: What is SMT? ;; A:: Simultaneous multithreading: several hardware threads share one core's execution resources.
- Q:: How do you expose ILP in a sum? ;; A:: Use multiple independent accumulators and combine at the end.

## You can now…
- [ ] Explain ILP and what limits it.
- [ ] Explain register renaming, issue windows and the reorder buffer.
- [ ] Compare OoO and VLIW, including who schedules and the trade-offs.
- [ ] Compute how many accumulators are needed to hide FMA latency.

## References
- J. Hennessy, D. Patterson, *Computer Architecture: A Quantitative Approach*, chapter 3.
- J. Fisher, *Very Long Instruction Word Architectures and the ELI-512*, ISCA 1983.
- Agner Fog, *The microarchitecture of Intel, AMD and VIA CPUs*.
