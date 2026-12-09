---
title: "Compiler pipeline and LLVM IR"
tier: core
crash: 1w
roles: [compiler]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Compiler pipeline and LLVM IR

> **Prereqs:** [compiling and linking](../01-foundations/04-compile-and-link.md), [reading assembly](../01-foundations/05-reading-assembly.md) · **Home of:** compiler structure, LLVM IR basics · **Used by:** every page in this section, [MLIR core](../14-mlir-ml-compilers/01-mlir-core.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- A compiler has a **front end** (parse, type-check, build IR), a **middle end** (target-independent optimisation on IR), and a **back end** (instruction selection, scheduling, register allocation, emission).
- **LLVM IR** is a typed, SSA, three-address IR: functions of basic blocks ending in terminators (`br`, `ret`), with `phi` nodes.
- One IR lets many front ends (Clang, Rust, Flang, MLIR) share optimisations and many back ends.
- `clang -O2 -S -emit-llvm` shows the IR; `opt` runs passes; `llc` generates assembly.
- Learn by compiling small functions and reading the IR before and after passes.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Why do compilers use an intermediate representation?* — It decouples languages from targets (M front ends × N back ends become M + N), and gives one place to implement optimisations.
2. *What does LLVM IR look like?* — Typed SSA instructions like %3 = add i32 %1, %2 inside basic blocks with explicit branches and phi nodes.
3. *What does each part of the pipeline do?* — Front end: language to IR. Middle end: optimise IR. Back end: lower IR to machine code for a target.

</details>
<!-- p0:end -->

---

## Why it exists

Every compiler you'll work on (Clang, an MLIR-based ML compiler, a kernel compiler for AIE) has the same skeleton. Knowing it lets you place any problem: is this a front-end issue, a missed optimisation, or a code-generation bug? LLVM IR is the most widely used concrete IR, the target of MLIR's final lowering, and the language of LLVM-based back ends like Peano, so it's the best anchor for the abstract concepts in this section.

## Mental model

A translation agency. The front desk (front end) understands the client's language and writes a neutral internal memo (IR). Editors (middle end) improve the memo without caring who sent it or where it's going. Specialists (back end) rewrite it for the specific destination (target machine).

```
 source ─► front end ─► IR ─► middle end (opt passes) ─► IR ─► back end ─► machine code
 C/C++       Clang          LLVM IR       InstCombine, GVN,          instruction selection,
 Rust        rustc                        LICM, inlining, …          scheduling, regalloc
 MLIR        (lowering)                                              → x86, AArch64, AIE …
```

**Where the analogy breaks:** the editors do use some target information (vector widths, costs) through target hooks, so the middle end isn't fully target-blind.

## Core concepts

### 1. The three phases
- **Front end:** parse, check semantics, emit IR.
- **Middle end:** target-independent analyses and optimisations on IR (most of `opt`).
- **Back end:** select machine instructions, schedule them, allocate registers, emit assembly or object code (`llc`).
Sharing one IR turns M languages × N targets into M + N components.

### 2. LLVM IR essentials
Typed, SSA, three-address instructions inside basic blocks; functions with explicit control flow; terminators end blocks; `phi` merges values; memory accessed through `load`/`store` and pointers; `getelementptr` computes addresses.
```llvm
define i32 @sum(ptr %a, i32 %n) {         ; assumes n >= 1
entry:
  br label %loop
loop:
  %i   = phi i32 [ 0, %entry ], [ %i.next, %loop ]
  %acc = phi i32 [ 0, %entry ], [ %acc.next, %loop ]
  %p   = getelementptr inbounds i32, ptr %a, i32 %i
  %v   = load i32, ptr %p
  %acc.next = add i32 %acc, %v
  %i.next   = add i32 %i, 1
  %done = icmp eq i32 %i.next, %n
  br i1 %done, label %exit, label %loop
exit:
  ret i32 %acc.next
}
```

### 3. Tools
`clang -O2 -S -emit-llvm` emits IR; `opt -passes=...` runs passes; `llc` produces assembly; `llvm-dis`/`llvm-as` convert bitcode; Compiler Explorer shows IR after each pass.

### 4. How front ends produce SSA
Clang first emits locals as stack slots (`alloca` + loads/stores); the **mem2reg/SROA** passes promote them to SSA registers with phi nodes. That's why `-O0` IR is full of loads and stores.

### Running example
The GEMM loop nest compiles to three nested loops of this shape; at `-O2`, LLVM hoists invariant address computations, may interchange or vectorise the inner loop, and unrolls it. Comparing `-O0` and `-O2` IR for the lab's GEMM is a good exercise.

### 🔬 P2: Deeper IR features
Poison and undef semantics, metadata (TBAA, loop hints), intrinsics, attributes (noalias, nocapture), calling conventions, and how the new pass manager organises pipelines.

## In my work

Prompts:
- Where does LLVM IR appear in the AIE toolchain (core code compiled by Peano), and what does MLIR handle before that?
- Which phase would you suspect first for a wrong-result bug that appears only on AIE?

## Across the industry

| Compiler | Front end | Middle IR | Back end |
|---|---|---|---|
| Clang/LLVM | Clang | LLVM IR | LLVM targets |
| GCC | GCC front ends | GIMPLE / RTL | GCC targets |
| ML compilers | importers (torch, ONNX) | MLIR dialects / HLO / Relax | LLVM, PTX, SPIR-V, vendor |
| JVM / V8 | bytecode | sea-of-nodes / graph IRs | JIT back ends |

## Gotchas

- **Reading `-O0` IR as representative** of optimised code.
- **Confusing SSA values with memory:** loads and stores still exist for real memory.
- **Assuming the middle end is target-independent:** cost models use target info.

## Recall
- Q:: Emit LLVM IR from clang? ;; A:: clang -O2 -S -emit-llvm file.c.
- Q:: Tool to run LLVM passes? ;; A:: opt.
- Q:: Tool to turn IR into assembly? ;; A:: llc.
- Q:: What is a terminator instruction? ;; A:: The last instruction of a basic block that transfers control (br, ret, switch).
- Q:: Is LLVM IR in SSA form? ;; A:: Yes.

## You can now…
- [ ] Explain front end, middle end and back end and what each does.
- [ ] Read basic LLVM IR including phi nodes and getelementptr.
- [ ] Use clang, opt and llc to inspect each stage.
- [ ] Explain how mem2reg/SROA produce SSA from stack slots.

## References
- LLVM Language Reference Manual (llvm.org/docs/LangRef.html).
- Cooper & Torczon, *Engineering a Compiler*, chapter 1.
- C. Lattner, *LLVM* in *The Architecture of Open Source Applications*.
