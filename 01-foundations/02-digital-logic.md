---
title: "Digital logic"
tier: brief
crash: none
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Digital logic

> **Prereqs:** [number systems](01-number-systems.md) · **Home of:** digital logic basics · **Used by:** [ISA](../02-computer-architecture/01-isa.md), [pipelining](../02-computer-architecture/02-pipelining.md), [FPGA and RISC-V](../04-embedded-architecture/09-fpga-and-riscv.md), [HLS programming](../05-embedded-software/05-hls-programming.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- **Combinational** logic (gates: AND, OR, NOT, XOR, MUX) computes outputs from current inputs only.
- **Sequential** logic adds state: flip-flops capture inputs on a clock edge; registers are groups of flip-flops.
- A **finite state machine** = state register + next-state logic + output logic (Moore: outputs depend on state; Mealy: on state and inputs).
- **Timing**: the clock period must exceed the longest combinational path (critical path) plus setup time; pipelining shortens that path.
- Hardware is parallel by default: every gate works every cycle, which is why accelerators and FPGAs can do many operations at once.

**Must-know numbers and formulas**
- Max frequency ≈ 1 ÷ (clock-to-Q + critical path delay + setup time).

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Combinational vs sequential logic?* — Combinational depends only on current inputs; sequential also depends on stored state updated on clock edges.
2. *What limits clock frequency?* — The critical path: the slowest register-to-register combinational path, plus flip-flop setup and clock-to-Q times.
3. *Moore vs Mealy machine?* — Moore outputs depend only on the current state; Mealy outputs depend on state and current inputs, so they can react a cycle earlier.

</details>
<!-- p0:end -->

---

<!-- brief page: keep the 2-minute box plus short, complete basics. Drop sections that don't apply. -->

## Why it exists
Every hardware idea in this repo (pipelines, systolic arrays, initiation intervals, clock frequencies, FPGA resource use) is built from gates and flip-flops. A little digital logic makes those ideas concrete and lets you talk to hardware engineers in their terms.

## Mental model
```
inputs ─▶ [combinational logic] ─▶ D ┌────┐ Q ─▶ next stage
                                     │ FF │
clock ──────────────────────────────▶└────┘
```
Between two clock edges, signals ripple through gates; at the edge, flip-flops capture the results. The slowest ripple path (critical path) sets the clock speed.

## Core concepts
- **Gates**: AND, OR, NOT, NAND, NOR, XOR; NAND alone can build anything. Boolean algebra and Karnaugh maps simplify expressions.
- **Combinational blocks**: multiplexer (select one of N inputs), decoder, adder (ripple-carry: slow, O(n) delay; carry-lookahead: O(log n)), comparator, multiplier (array or Booth/Wallace tree).
- **Sequential elements**: latch (level-sensitive), D flip-flop (edge-triggered), register (n flip-flops), counter, shift register.
- **Finite state machines**: state register + next-state logic + output logic; **Moore** (output from state only) vs **Mealy** (from state and inputs). Used for protocol controllers, DMA engines, bus handshakes.
- **Timing**: T_clk ≥ t_clk→Q + t_logic(critical path) + t_setup; hold time must also be met (data stable after the edge). f_max = 1 / T_clk.
- **Pipelining in hardware**: insert registers to cut the critical path → higher f_max, more latency in cycles, same or better throughput.
- **Clock domains**: signals crossing between unrelated clocks need synchronisers (two flip-flops) or async FIFOs, or metastability causes random failures.
- **Area/power**: more gates = more area and dynamic power (switching); multipliers are big, adders small; an 8-bit multiplier is roughly (8/32)² ≈ 1/16 the size of a 32-bit one.

## In my work
HLS and AIE work both meet this level: an HLS pipeline's II and clock target depend on critical paths the tool reports; PL ↔ AIE interfaces cross clock domains through FIFOs. Explaining why int8 MACs are cheap (multiplier area scales roughly with bits squared) comes straight from here.

## Across the industry
| Level | Description language / tool |
|---|---|
| RTL | Verilog/SystemVerilog, VHDL, Chisel |
| HLS | C++ → RTL (Vitis HLS, Catapult) |
| Synthesis / timing | Vivado, Design Compiler, static timing analysis |

## Gotchas
- Latches inferred by incomplete `if`/`case` in RTL are a classic bug.
- Timing failures appear as random wrong results, not compile errors, if ignored.
- Clock-domain crossings without synchronisers fail rarely and unpredictably.

## Recall
- Q:: What does a flip-flop do? ;; A:: Stores one bit, updating it from its input on a clock edge.
- Q:: What is a multiplexer? ;; A:: A circuit that selects one of several inputs onto an output using select lines.
- Q:: Define setup time. ;; A:: How long a flip-flop's input must be stable before the clock edge.
- Q:: How does pipelining raise clock frequency? ;; A:: It inserts registers to split a long combinational path into shorter stages.
- Q:: What is a critical path? ;; A:: The longest combinational delay between registers; it sets the minimum clock period.

## You can now…
- [ ] Explain combinational vs sequential logic and draw a Moore FSM
- [ ] Compute f_max from path delays and explain how pipelining raises it
- [ ] Explain why low-precision multipliers are cheaper

## References
- Harris and Harris, *Digital Design and Computer Architecture*
- Patterson and Hennessy, appendix A (The Basics of Logic Design)
