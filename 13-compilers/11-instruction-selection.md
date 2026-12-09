---
title: "Instruction selection"
tier: brief
crash: 4w
roles: [compiler]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Instruction selection

> **Prereqs:** [pipeline and LLVM IR](01-pipeline-and-llvm-ir.md), [ISA](../02-computer-architecture/01-isa.md) · **Home of:** instruction selection · **Used by:** [instruction scheduling](12-instruction-scheduling.md), [register allocation](13-register-allocation.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Instruction selection maps IR operations to target instructions, choosing patterns that cover the IR at lowest cost.
- LLVM's **SelectionDAG** builds a DAG per basic block, legalises types and operations, then matches **TableGen** patterns.
- **GlobalISel** works on whole functions with a generic machine IR, aiming for speed and modularity.
- **Legalisation** splits or promotes unsupported types and operations (e.g. 128-bit adds on a 64-bit target).
- Complex instructions (FMA, addressing modes, vector shuffles) are found by matching larger patterns.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *SelectionDAG vs GlobalISel?* — SelectionDAG works per basic block on a DAG with a separate legalisation phase; GlobalISel works on whole functions with generic machine instructions, faster and able to optimise across blocks.
2. *What is legalisation?* — Converting operations and types the target doesn't support into ones it does.
3. *How are patterns described in LLVM?* — In TableGen .td files that map DAG patterns to target instructions.

</details>
<!-- p0:end -->

---

<!-- brief page: keep the 2-minute box plus short, complete basics. Drop sections that don't apply. -->

## Why it exists
IR operations are generic (`add i64`, `load`, `fmul <8 x float>`); targets have specific instructions with addressing modes, fused ops and type limits. Instruction selection bridges them, and its pattern choices decide code quality.

## Mental model
Tile a tree (or DAG) of IR operations with instruction-shaped patterns; each pattern covers several nodes and has a cost; pick the cheapest covering.
```
add(mul(a, b), c)   →  one FMA         (covers 2 nodes)
load(add(base, shl(i, 3)))  →  mov r, [base + i*8]   (address mode covers 3 nodes)
```

## Core concepts
**LLVM back end pipeline:**
```
LLVM IR → (ISel) → MachineInstr with virtual regs → scheduling → regalloc → prolog/epilog → MC → object
```
- **SelectionDAG** (default for most targets): builds a DAG per basic block → **type legalisation** (promote i8 to i32, expand i128 to two i64, split or widen vectors) → **operation legalisation** (expand unsupported ops into sequences or libcalls) → DAG combine → **pattern matching** from TableGen `.td` patterns → scheduling.
- **GlobalISel**: works on the whole function using generic machine IR (`G_ADD`, `G_LOAD`): IRTranslator → Legalizer → RegBankSelect → InstructionSelect. Faster and can see across blocks; AArch64 uses it at -O0 by default.
- **FastISel**: quick, low-quality selection for -O0.
- **TableGen patterns**: `def : Pat<(fadd (fmul $a, $b), $c), (VFMADD $a, $b, $c)>;` plus instruction definitions with operands, encodings and scheduling info.
- **Custom lowering**: C++ hooks (`LowerOperation`) for things patterns can't express (calls, vector shuffles, intrinsics).

**Theory**: optimal tree covering is linear-time with dynamic programming (BURS / tree-pattern matchers); optimal DAG covering is NP-complete, so DAG selectors use greedy heuristics.

## In my work
AIE has its own LLVM back end (Peano / llvm-aie) alongside AMD's proprietary chess compiler. Selection there must map vector ops to wide VLIW slots and special units (MAC, shuffle, SRS for shift-round-saturate). Writing a new kernel often means checking the generated assembly to see whether a fused op was selected or expanded into slow sequences.

## Across the industry
| Compiler | Selector |
|---|---|
| LLVM (x86, AArch64, AMDGPU, NVPTX) | SelectionDAG, GlobalISel |
| GCC | RTL with machine description patterns |
| Cranelift / Go | simpler pattern-based, fast compile |
| ML DSLs (Triton) | lower to LLVM, rely on LLVM ISel |

## Gotchas
- Illegal types (i128, odd vector widths) get expanded into many instructions; know your target's legal types.
- Selection happens per block in SelectionDAG, so patterns spanning blocks are missed.
- A missing pattern often shows up as a libcall or "cannot select" error in a new back end.

## Recall
- Q:: What does instruction selection produce? ;; A:: Machine instructions (still with virtual registers).
- Q:: Example of a complex pattern? ;; A:: Fusing multiply and add into an FMA instruction.
- Q:: What is tree covering? ;; A:: Selecting instruction patterns to cover the IR tree at minimum cost.
- Q:: Which LLVM selector is function-wide? ;; A:: GlobalISel.
- Q:: Where are target instructions defined? ;; A:: TableGen files.

## You can now…
- [ ] Describe the LLVM back-end stages from IR to object code
- [ ] Explain type and operation legalisation with an example
- [ ] Compare SelectionDAG and GlobalISel

## References
- LLVM documentation: The LLVM Target-Independent Code Generator
- LLVM GlobalISel documentation
- Appel, *Modern Compiler Implementation*, chapter 9
- Xilinx llvm-aie (Peano) repository
