---
title: "Testing compilers"
tier: core
crash: 4w
roles: [compiler]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Testing compilers

> **Prereqs:** [LLVM in practice](../13-compilers/14-llvm-in-practice.md), [compiler debugging](../09-debugging-profiling/07-compiler-debugging.md) · **Home of:** compiler testing · **Used by:** [miscompile runbook](06-runbook-miscompile.md), [contributing upstream](../08-build-and-codebases/06-contributing-upstream.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- **lit + FileCheck**: each test is an input file with RUN lines and CHECK patterns; the backbone of LLVM/MLIR testing.
- **Differential testing**: compare compiled output with a reference (interpreter, another compiler, NumPy) on many inputs.
- **Fuzzing** (random programs or IR) finds crashes and miscompiles; reducers (**llvm-reduce**, **mlir-reduce**, **creduce**) shrink failures to small repros.
- **Bisection**: `git bisect` for the commit, `-opt-bisect-limit` for the pass.
- Every bug fix gets a regression test.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *How does a FileCheck test work?* — The RUN line pipes the input through a tool; FileCheck checks the output against CHECK, CHECK-NEXT, CHECK-NOT lines in order.
2. *How do you find a miscompile?* — Differential test against a reference to detect it, reduce the input, bisect commits and passes to find the cause, then add a regression test.
3. *Why reduce test cases?* — A tiny repro is faster to debug, easier for others to understand, and becomes a good regression test.

</details>
<!-- p0:end -->

---

## Why it exists

Compilers transform programs in ways that are easy to get subtly wrong, and a miscompile can silently corrupt results for every user. Production compiler teams rely on layered testing: precise unit tests of IR transformations, end-to-end correctness tests, randomised testing, and fast reduction of failures. Interviewers for compiler roles ask how you'd test a new pass.

## Mental model

Quality control at several distances: inspecting each part under a magnifier (lit tests on one pass), test-driving the finished car (end-to-end runs against references), and crash-testing random cars off the line (fuzzing and differential testing).

```mlir
// RUN: mlir-opt %s --canonicalize | FileCheck %s
// CHECK-LABEL: func @add_zero
// CHECK-NOT:     arith.addi
// CHECK:         return %arg0
func.func @add_zero(%arg0: i32) -> i32 {
  %c0 = arith.constant 0 : i32
  %0 = arith.addi %arg0, %c0 : i32
  return %0 : i32
}
```

**Where the analogy breaks:** compiler inputs are programs, so the space of "cars" is infinite; random generation and reduction are essential to explore it.

## Core concepts

### 1. lit and FileCheck
Each test file contains RUN lines (commands with `%s` for the file) and CHECK lines matched in order against output: `CHECK`, `CHECK-NEXT`, `CHECK-NOT`, `CHECK-LABEL`, `CHECK-DAG`, variables (`[[X:%.*]]`). Tests are small, fast and precise; every functional change needs one.

### 2. End-to-end and numerical tests
Compile and run models or kernels, compare against a reference with tolerances ([numerical validation](02-numerical-validation.md)), across shapes, dtypes and targets.

### 3. Differential testing
Compare outputs of two implementations (two compilers, two optimisation levels, compiled vs interpreted, CPU vs accelerator) on the same inputs; disagreements point to bugs.

### 4. Fuzzing
Random program generators (Csmith, YARPGen for C/C++; IR fuzzers for LLVM/MLIR) and coverage-guided fuzzing (libFuzzer) of parsers and passes find crashes and miscompiles humans don't think of.

### 5. Reduction and bisection
llvm-reduce, mlir-reduce, creduce shrink failures; git bisect and opt-bisect localise them ([compiler debugging](../09-debugging-profiling/07-compiler-debugging.md)).

### 6. Continuous integration
Run unit tests on every change, larger suites nightly, performance benchmarks with thresholds ([performance regression](03-performance-regression.md)), and sanitizer builds of the compiler.

### Running example
Testing a new tile-and-fuse pattern for matmul + ReLU: lit tests checking the produced loop structure and slice offsets for divisible and non-divisible sizes; an end-to-end test comparing results with NumPy for sizes 1, 197, 1024; a differential test comparing the fused vs unfused pipeline outputs; a fuzz harness generating random shapes.

### 🔬 P2: Advanced verification
Translation validation (Alive2 for LLVM peephole rewrites), property-based testing of rewrite patterns, formal semantics for dialects, and metamorphic testing.

## In my work

Prompts:
- How would you test an AIE lowering end to end, from MLIR to hardware results, in CI without hardware for every run (simulation tiers)?
- What lit tests would you write for a new ObjectFIFO lowering feature?

## Across the industry

| Project | Main test tools |
|---|---|
| LLVM / MLIR | lit + FileCheck, unit tests, fuzzers, buildbots |
| IREE | lit, e2e test suites per target |
| Triton | Python tests vs PyTorch references |
| PyTorch Inductor | OpInfo-based tests, accuracy and benchmark suites |

## Gotchas

- **CHECK lines that match too much** (pass for the wrong reasons) or too little (brittle).
- **Only testing divisible sizes.**
- **No regression test** after fixing a bug.

## Recall
- Q:: What does CHECK-NOT do? ;; A:: Fails if the pattern appears between surrounding matches.
- Q:: Reducer for MLIR? ;; A:: mlir-reduce.
- Q:: General C/C++ reducer? ;; A:: creduce (or cvise).
- Q:: What is differential testing? ;; A:: Comparing outputs of two implementations on the same inputs.
- Q:: Run lit tests in LLVM? ;; A:: llvm-lit path/to/tests (or ninja check-…).

## You can now…
- [ ] Write lit/FileCheck tests with the main directives.
- [ ] Design end-to-end and differential tests for a compiler feature.
- [ ] Explain fuzzing and reduction for compilers.
- [ ] Plan CI tiers for a compiler project.

## References
- LLVM Testing Infrastructure Guide; FileCheck documentation.
- X. Yang et al., *Finding and Understanding Bugs in C Compilers* (Csmith), PLDI 2011.
- N. Lopes et al., *Alive2*, PLDI 2021.
