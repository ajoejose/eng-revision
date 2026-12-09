---
title: "Debugging compilers"
tier: core
crash: 4w
roles: [compiler]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Debugging compilers

> **Prereqs:** read after [13 Compilers](../13-compilers/README.md) and [14 MLIR](../14-mlir-ml-compilers/README.md); [gdb](01-gdb.md) · **Home of:** debugging compilers · **Used by:** [miscompile runbook](../16-production-engineering/06-runbook-miscompile.md), [compiler testing](../16-production-engineering/01-compiler-testing.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Read after [13 Compilers](../13-compilers/README.md) and [14 MLIR](../14-mlir-ml-compilers/README.md).
- LLVM: `-print-after-all` / `-print-before=pass`, `-debug-only=pass-name` (assertions build), and `-opt-bisect-limit=N` to find which pass breaks a program.
- MLIR: `--mlir-print-ir-after-all`, `--mlir-print-ir-after-failure`, `--mlir-print-ir-before=pass`, `--debug-only=…`; reproduce one step with `mlir-opt`.
- Shrink a failing input with `llvm-reduce`, `mlir-reduce` or `creduce` before debugging.
- For a crash inside a pass: run the tool under gdb, break on the failing assertion or `llvm::report_fatal_error`, and dump IR with `op->dump()`.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *How do you find which LLVM pass miscompiles a program?* — Use -opt-bisect-limit to binary-search the number of passes run until the output changes from right to wrong; the last pass enabled is the culprit.
2. *How do you reproduce an MLIR pipeline failure?* — Print the IR before the failing pass (or after failure), save it, and run just that pass with mlir-opt.
3. *How do you debug a crash in an MLIR pass?* — Run mlir-opt in gdb on the reduced input, break on the assertion, walk the stack, and call op->dump() to print the IR being transformed.

</details>
<!-- p0:end -->

---

## Why it exists

Compiler bugs show up as crashes (assertion failures), wrong output (miscompiles) or missed optimisations. Each needs a different approach, and LLVM/MLIR provide specific tools for all three. Efficient compiler debugging is a daily skill for compiler engineers and a common interview discussion ("how would you find which pass broke this?").

## Mental model

A factory assembly line with cameras at every station. Print the product after each station to see where it went wrong, run the line only up to station N to bisect, and shrink the faulty product to the smallest piece that still shows the defect.

```
 1. reproduce with the smallest command (mlir-opt / opt / llc on saved IR)
 2. reduce the input            (mlir-reduce / llvm-reduce / creduce)
 3. localise the pass           (--mlir-print-ir-after-all, -opt-bisect-limit)
 4. inspect inside the pass     (gdb, -debug-only=<pass>, op->dump())
 5. fix + regression test       (lit / FileCheck)
```

**Where the analogy breaks:** some bugs depend on pass interactions, so the "faulty station" is the one that exposes a problem created earlier.

## Core concepts

### 1. Reproducing
Save the input IR before the failing stage (`--mlir-print-ir-before=<pass>`, `-print-before`, `--mlir-print-ir-after-failure`) and rerun just the failing pass with `mlir-opt` / `opt`. Crash reproducers (`--mlir-pass-pipeline-crash-reproducer`) save a self-contained file.

### 2. Reducing
`mlir-reduce` and `llvm-reduce` shrink IR while an "interestingness" script still reports the bug; `creduce`/`cvise` shrink C/C++ sources. Small repros make root causes obvious and become tests.

### 3. Localising
- **Print IR** after every pass and find the first wrong transformation.
- **opt-bisect** (`-opt-bisect-limit=N`) runs only the first N optimisation passes; binary-search N for miscompiles.
- **Debug counters** (`-debug-counter`) limit how many times a transformation fires.

### 4. Inside the pass
Run the tool under gdb, break on the assertion or `llvm::report_fatal_error`; call `op->dump()`, `F.dump()` or `V->dump()` to print IR from the debugger; `-debug-only=<DEBUG_TYPE>` prints a pass's debug output (assertion builds).

### 5. Missed optimisations
Optimisation remarks (`-Rpass`, `-Rpass-missed`, `-Rpass-analysis`) explain why vectorisation or inlining didn't happen.

### Running example
A tiled matmul produces wrong results after a custom fusion pattern. Print IR before and after the fusion pass, compare the indexing of the fused producer's slice (an off-by-one in the slice offset), reduce the input to a 2-op function with `mlir-reduce`, fix the offset computation and add the reduced case as a lit test.

### 🔬 P2: Deeper tooling
Translation validation (Alive2), differential testing against interpreters, fuzzers (Csmith, YARPGen, mlir-smith style), and sanitizer builds of the compiler itself.

## In my work

Prompts:
- What's your standard sequence for an AIE lowering crash vs a wrong-result bug on hardware?
- How do you check whether a wrong result comes from the compiler, the kernel, the runtime or the test?

## Across the industry

| Tool | LLVM | MLIR |
|---|---|---|
| Print IR per pass | -print-after-all | --mlir-print-ir-after-all |
| Bisect passes | -opt-bisect-limit | pipeline splitting by hand |
| Reduce | llvm-reduce, bugpoint | mlir-reduce |
| Debug output | -debug-only | --debug-only |

## Gotchas

- **Debugging the whole pipeline** instead of the single failing pass.
- **Release builds without assertions** hiding the real error.
- **Not keeping the reduced case** as a regression test.

## Recall
- Q:: LLVM flag to show debug output from one pass? ;; A:: `-debug-only=<pass-name>` (needs an assertions build).
- Q:: MLIR flag to print IR after every pass? ;; A:: --mlir-print-ir-after-all.
- Q:: Tool to reduce a failing LLVM IR file? ;; A:: llvm-reduce.
- Q:: Print an MLIR op from gdb? ;; A:: call op->dump().
- Q:: What does -opt-bisect-limit do? ;; A:: Runs only the first N optimisation passes.

## You can now…
- [ ] Reproduce a compiler failure with a single-pass command.
- [ ] Reduce failing inputs with llvm-reduce or mlir-reduce.
- [ ] Localise a miscompile with IR printing and opt-bisect.
- [ ] Debug inside a pass with gdb and dump calls.

## References
- LLVM documentation: How to Submit an LLVM Bug Report, OptBisect, llvm-reduce.
- MLIR documentation: Debugging tips, mlir-reduce.
- J. Regehr et al., *Test-Case Reduction for C Compiler Bugs* (C-Reduce), PLDI 2012.
