---
title: "LLVM in practice"
tier: core
crash: 4w
roles: [compiler]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# LLVM in practice

> **Prereqs:** [pipeline and LLVM IR](01-pipeline-and-llvm-ir.md), [building LLVM and MLIR](../08-build-and-codebases/03-building-llvm-and-mlir.md), [contributing upstream](../08-build-and-codebases/06-contributing-upstream.md) · **Home of:** working with LLVM's code base · **Used by:** [compiler testing](../16-production-engineering/01-compiler-testing.md), portfolio work

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- The **new pass manager** runs passes over modules, functions and loops with analysis caching.
- Write a pass as a class with `run(Function &F, FunctionAnalysisManager &AM)`, register it with a plugin, and run it with `opt -passes=…`.
- **TableGen** generates instruction tables, patterns and options from .td files.
- Test with **lit** + **FileCheck**: input IR plus CHECK lines for the expected output.
- **Peano (llvm-aie)** is an open LLVM back end for AMD AI Engine cores, used by the mlir-aie flow.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *How do you write and run an out-of-tree LLVM pass?* — Implement a PassInfoMixin with run(), register it in a plugin via llvmGetPassPluginInfo, build it as a shared library, then opt -load-pass-plugin=lib.so -passes=mypass in.ll.
2. *What is FileCheck for?* — Checking that tool output matches patterns in the test file's CHECK lines.
3. *Why does LLVM use TableGen?* — To generate large, repetitive tables (instructions, registers, patterns) from concise declarative descriptions.

</details>
<!-- p0:end -->

---

## Why it exists

Knowing compiler theory isn't enough: interviews and real work expect you to write a pass, read TableGen, write lit tests, and navigate LLVM's huge code base. Peano (llvm-aie), the open AIE back end, is an LLVM target, so this is also the bridge between your work and upstream LLVM.

## Mental model

A large workshop with a standard workbench. Every tool (pass) plugs into the same bench (pass manager), uses shared measuring instruments (analyses, cached and invalidated automatically), and is checked by the same quality inspectors (lit + FileCheck tests).

```
 opt -passes='function(my-pass)' in.ll -S -o out.ll
      │                │
      │                └── pass plugin registered by name
      └── new pass manager: module → CGSCC → function → loop pass managers,
          analysis managers cache DominatorTree, LoopInfo, AA, …
```

**Where the analogy breaks:** passes must declare which analyses they preserve; forgetting to invalidate gives stale analyses and subtle bugs.

## Core concepts

### 1. The new pass manager
Passes are classes with a `run` method on a unit of IR (module, function, loop) taking an analysis manager; they return which analyses they preserve. Pipelines are described as text (`-passes='...'`).

### 2. Writing an out-of-tree pass plugin
```cpp
#include "llvm/IR/PassManager.h"
#include "llvm/Passes/PassBuilder.h"
#include "llvm/Passes/PassPlugin.h"
using namespace llvm;

struct CountInsts : PassInfoMixin<CountInsts> {
  PreservedAnalyses run(Function &F, FunctionAnalysisManager &) {
    unsigned N = 0;
    for (BasicBlock &BB : F) N += BB.size();
    errs() << F.getName() << ": " << N << " instructions
";
    return PreservedAnalyses::all();
  }
};

extern "C" LLVM_ATTRIBUTE_WEAK PassPluginLibraryInfo llvmGetPassPluginInfo() {
  return {LLVM_PLUGIN_API_VERSION, "CountInsts", "0.1", [](PassBuilder &PB) {
    PB.registerPipelineParsingCallback(
        [](StringRef Name, FunctionPassManager &FPM,
           ArrayRef<PassBuilder::PipelineElement>) {
          if (Name != "count-insts") return false;
          FPM.addPass(CountInsts());
          return true;
        });
  }};
}
```
Build as a shared library and run `opt -load-pass-plugin=./libCountInsts.so -passes=count-insts -disable-output in.ll`.

### 3. TableGen
Declarative `.td` files describe instructions, registers, calling conventions, scheduling models and selection patterns; `llvm-tblgen` generates C++ `.inc` files. Reading `.td` files is how you learn a target.

### 4. Testing with lit and FileCheck
Each test file has `RUN:` lines (commands) and `CHECK:` lines (expected output patterns). `llvm-lit` runs them; `update_test_checks.py` generates CHECK lines for IR tests.

### 5. Targets and Peano
A target implements instruction selection (SelectionDAG or GlobalISel), register info, scheduling models, frame lowering and assembly printing. Peano (llvm-aie) is such a target for AI Engine cores, maintained as an open-source fork.

### Running example
Write a pass that counts the FMAs in the lab GEMM's IR at `-O2`, compare the count before and after loop vectorisation (`-passes='loop-vectorize'`), and add a lit test checking the vectorised IR contains `<8 x float>` FMAs on an AVX2 target.

### 🔬 P2: Contributing and deeper internals
Debug counters and `-debug-only`, the opt-bisect mechanism, writing a GlobalISel legaliser, adding a scheduling model, and the upstream review process (GitHub PRs, area code owners).

## In my work

Prompts:
- Which parts of a VLIW target (scheduling model, packetizer, register classes) matter most for AIE code quality, and where would you look in Peano for them?
- What small public contribution to Peano or mlir-aie could you make as a portfolio item?

## Across the industry

| | LLVM | GCC | MLIR |
|---|---|---|---|
| Pass framework | new pass manager | pass manager (tree/RTL passes) | MLIR pass manager |
| Declarative descriptions | TableGen | machine descriptions (.md) | ODS / TableGen |
| Tests | lit + FileCheck | DejaGnu | lit + FileCheck |

## Gotchas

- **Forgetting to report modified IR** (returning `all()` after changes) leads to stale analyses.
- **Plugin built against a different LLVM version** than `opt` fails to load or crashes.
- **Over-specific CHECK lines** that break with unrelated changes; check what matters.

## Recall
- Q:: Run specific passes with opt? ;; A:: opt -passes='instcombine,loop-unroll' in.ll.
- Q:: What does an analysis manager do? ;; A:: Computes and caches analyses for passes, invalidating them when IR changes.
- Q:: Test runner in LLVM? ;; A:: lit.
- Q:: Open LLVM back end for AIE? ;; A:: Peano (llvm-aie).
- Q:: Where are LLVM's target descriptions? ;; A:: TableGen .td files under lib/Target.

## You can now…
- [ ] Write and run an out-of-tree LLVM pass plugin.
- [ ] Explain the new pass manager and analysis invalidation.
- [ ] Read a TableGen instruction definition.
- [ ] Write a lit/FileCheck test.

## References
- LLVM docs: Writing an LLVM Pass (new pass manager), TableGen Overview, LLVM Testing Infrastructure Guide.
- github.com/Xilinx/llvm-aie (Peano).
- LLVM Developer Meeting tutorials on writing passes and back ends.
