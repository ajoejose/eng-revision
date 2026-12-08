---
title: "Testing compilers"
tier: core
crash: 4w
roles: [compiler]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Testing compilers

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** lit and FileCheck, differential testing, fuzzing, llvm-reduce, mlir-reduce, creduce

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
TODO

## Mental model
TODO (one analogy + one diagram + where the analogy breaks)

## Core concepts
TODO

## In my work
TODO (public sources only. Prompts: why does XDNA do it this way? what breaks if…? why does NVIDIA differ?)

## Across the industry
TODO (one comparison table)

## Gotchas
TODO

## Recall
- Q:: What does CHECK-NOT do? ;; A:: Fails if the pattern appears between surrounding matches.
- Q:: Reducer for MLIR? ;; A:: mlir-reduce.
- Q:: General C/C++ reducer? ;; A:: creduce (or cvise).
- Q:: What is differential testing? ;; A:: Comparing outputs of two implementations on the same inputs.
- Q:: Run lit tests in LLVM? ;; A:: llvm-lit path/to/tests (or ninja check-…).

## You can now…
- [ ] TODO

## References
TODO
