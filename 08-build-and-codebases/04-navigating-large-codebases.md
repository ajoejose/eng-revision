---
title: "Navigating large codebases"
tier: brief
crash: 4w
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Navigating large codebases

> **Prereqs:** [git](05-git.md), [CMake](01-cmake.md) · **Home of:** navigating large codebases · **Used by:** [contributing upstream](06-contributing-upstream.md), [building LLVM and MLIR](03-building-llvm-and-mlir.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Generate `compile_commands.json` and use **clangd** for go-to-definition, references and call hierarchies.
- Search fast with **ripgrep** (`rg`); `git log -S 'text'` finds when code appeared; `git blame` and the linked review explain why.
- In LLVM/MLIR, find where things are registered: pass registration, `.td` (TableGen) files for ops and patterns, generated `.inc` files in the build tree.
- Start from tests: `lit` tests show expected input and output for a pass.
- Trace one example end to end (a single op through one pass) before reading broadly.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *How do you find where an MLIR op is defined?* — Search the dialect's .td file for the op name; the generated C++ is in the build directory's .inc files; behaviour lives in the dialect's .cpp files.
2. *How do you learn what a pass does quickly?* — Read its lit tests (input IR and CHECK lines), then run it with mlir-opt on a small example and compare.
3. *How do you find why a line exists?* — git blame to find the commit, then read the commit message and its review discussion.

</details>
<!-- p0:end -->

---

<!-- brief page: keep the 2-minute box plus short, complete basics. Drop sections that don't apply. -->

## Why it exists
LLVM has millions of lines; MLIR, PyTorch and vendor stacks are similar. New jobs and interview take-homes require becoming productive in unfamiliar code quickly. A repeatable method beats reading files top to bottom.

## Mental model
Navigate by **one concrete example**, outward from a test:
```
lit test (input → expected output) → pass registration → pass entry (runOnOperation) → patterns → helpers
```
Use tooling for "where is X defined/used", and history for "why is it like this".

## Core concepts
- **Editor intelligence**: `-DCMAKE_EXPORT_COMPILE_COMMANDS=ON`, link `compile_commands.json` to the repo root, use **clangd** (go to definition, find references, call hierarchy, type hierarchy).
- **Search**: `rg 'createCanonicalizerPass'`, `rg -t cpp -w 'TilingInterface'`, `rg --files | rg Vectoriz`; generated code lives in the build tree (`build/tools/mlir/include/…/*.inc`), so search there too.
- **History**: `git log -S 'foo(' --oneline`, `git log -L :runOnOperation:Pass.cpp`, `git blame`, then read the linked PR/review for the reasoning.
- **LLVM/MLIR landmarks**:
| What | Where |
|---|---|
| Pass definitions | `Passes.td` (TableGen) + `registerPasses`; options and pipeline names |
| Ops, attrs, types | `*Ops.td`, `*Attributes.td`, `*Types.td` (ODS) |
| Patterns | `populate…Patterns()` functions, DRR `.td` files |
| Tests | `mlir/test/…` lit files with `// RUN:` and `// CHECK:` lines |
| Tools | `mlir-opt --help` lists passes; `--mlir-print-ir-after-all` traces |
- **Run, don't just read**: run the pass on the test input with `mlir-opt`, add `-debug-only=<DEBUG_TYPE>` (debug builds) to see the pass's own logging, set a breakpoint in gdb.
- **Write it down**: a short map of components and data flow while exploring.

## In my work
mlir-aie mixes MLIR dialects, Python bindings (IRON), C++ kernels and runtime libraries. The fastest way in is a programming example: run its Makefile, look at the generated MLIR after each pass, then follow the lowering passes from the `aie` dialect to the CDO/ELF generation.

## Across the industry
| Tool | Use |
|---|---|
| clangd / ccls | C++ semantic navigation |
| ripgrep | fast text search |
| Sourcegraph, Kythe-based code search | cross-repo navigation (Google Code Search, LLVM via Sourcegraph) |
| ctags | lightweight fallback |

## Gotchas
- clangd without the right `compile_commands.json` gives wrong or missing results (wrong flags, missing generated headers until built).
- Macros and TableGen hide definitions from text search; search the generated `.inc` files.
- Don't refactor while exploring; understand first.

## Recall
- Q:: What file does clangd need? ;; A:: compile_commands.json.
- Q:: What does git log -S do? ;; A:: Finds commits that added or removed a string.
- Q:: Where are MLIR op definitions written? ;; A:: TableGen (.td) files using ODS.
- Q:: Fast code search tool? ;; A:: ripgrep (rg).
- Q:: Best first entry point to an unfamiliar pass? ;; A:: Its tests.

## You can now…
- [ ] Set up clangd with compile_commands.json for LLVM/MLIR
- [ ] Trace a pass from its lit test to its patterns
- [ ] Use pickaxe and blame to find why code exists

## References
- clangd documentation
- MLIR documentation: Pass infrastructure, Testing guide
- ripgrep user guide
