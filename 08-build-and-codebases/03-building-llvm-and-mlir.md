---
title: "Building LLVM and MLIR"
tier: core
crash: 4w
roles: [compiler]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Building LLVM and MLIR

> **Prereqs:** [CMake](01-cmake.md), [compiler flags](02-compiler-flags.md) · **Home of:** building LLVM/MLIR and out-of-tree projects · **Used by:** [LLVM in practice](../13-compilers/14-llvm-in-practice.md), [contributing upstream](06-contributing-upstream.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Build LLVM/MLIR with **CMake + Ninja**, `-DLLVM_ENABLE_PROJECTS=mlir`, only the targets you need (`-DLLVM_TARGETS_TO_BUILD=host`), and **lld** as linker.
- Use `RelWithDebInfo` or `Release` **with assertions** (`-DLLVM_ENABLE_ASSERTIONS=ON`) for development: fast but catches IR invariants.
- **ccache** (`-DLLVM_CCACHE_BUILD=ON`) makes rebuilds fast; limit parallel link jobs (`-DLLVM_PARALLEL_LINK_JOBS=2`) to avoid running out of RAM.
- Expect tens of GB of disk and plenty of RAM (16–32 GB+); the first build takes from tens of minutes to hours.
- mlir-aie builds against a pinned LLVM/MLIR version; follow its scripts so versions match.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *How do you make LLVM builds manageable on a laptop?* — Ninja, lld, ccache, build only needed targets and projects, limit link jobs, and use shared libs (-DBUILD_SHARED_LIBS=ON) for faster incremental links.
2. *Why enable assertions in development builds?* — LLVM/MLIR rely on asserts to catch invalid IR and API misuse early; release builds without them crash or miscompile silently.
3. *Why must mlir-aie use a specific LLVM commit?* — MLIR's C++ APIs change often; out-of-tree projects pin a version they're tested against.

</details>
<!-- p0:end -->

---

## Why it exists

Working on any LLVM- or MLIR-based compiler (including mlir-aie and Peano) starts with building LLVM. A naive build takes hours and can exhaust RAM; a well-configured one rebuilds in seconds after small changes. Being efficient here is a practical skill interviewers notice ("how do you iterate on an MLIR pass?").

## Mental model

A huge factory where you only need a few production lines running. Configure it to build only what you use (projects, targets), reuse what was built before (ccache), use the fastest assembly line (Ninja, lld), and don't let too many heavy jobs (links) run at once.

```bash
cmake -S llvm -B build -G Ninja \
  -DLLVM_ENABLE_PROJECTS="mlir" \
  -DLLVM_TARGETS_TO_BUILD="host" \
  -DCMAKE_BUILD_TYPE=Release -DLLVM_ENABLE_ASSERTIONS=ON \
  -DLLVM_ENABLE_LLD=ON -DLLVM_CCACHE_BUILD=ON \
  -DLLVM_PARALLEL_LINK_JOBS=2 \
  -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
ninja -C build check-mlir
```

**Where the analogy breaks:** some "lines" depend on others in non-obvious ways (TableGen must run before C++ compiles), so the first build always takes a while.

## Core concepts

### 1. Configuration choices
- **Projects:** only what you need (`mlir`, `clang`, `lld`).
- **Targets:** `host` (plus `NVPTX`, `AMDGPU` if needed) instead of all targets.
- **Build type:** `Release` or `RelWithDebInfo` **with assertions** for development; Debug builds are huge and slow.
- **Shared libraries** (`-DBUILD_SHARED_LIBS=ON`) speed incremental links (development only).

### 2. Speed and memory
Ninja for fast incremental builds, **lld** for fast linking, **ccache** for reuse across configurations and branches, limited parallel link jobs (links can use several GB each). Expect tens of GB of disk and 16–32 GB+ RAM for comfortable builds.

### 3. Out-of-tree projects
Projects like mlir-aie, torch-mlir and IREE build against a specific LLVM commit (submodule or pinned hash) using `find_package(MLIR)` from the LLVM build or install directory. Version mismatches are the most common build failure.

### 4. Iterating on a pass
Rebuild only the tool you need (`ninja mlir-opt`), run a single lit test (`build/bin/llvm-lit -v path/to/test.mlir`), and use `--mlir-print-ir-after-all` on small inputs.

### Running example
Building upstream MLIR plus a toy out-of-tree dialect: configure LLVM as above, then build the dialect with `-DMLIR_DIR=build/lib/cmake/mlir`; a change to one pattern rebuilds a few objects and relinks `toy-opt` in seconds.

### 🔬 P2: Build engineering
Distributed builds (distcc, remote execution with Bazel), precompiled headers, `-ftime-trace` to find slow headers, and CI caching strategies.

## In my work

Prompts:
- How does the public mlir-aie build pin LLVM, and what breaks if you use a different commit?
- What's your fastest edit-build-test loop for a single MLIR pass?

## Across the industry

| Project | How it gets LLVM |
|---|---|
| mlir-aie | pinned LLVM build (wheels or source) |
| IREE | LLVM submodule |
| torch-mlir | LLVM submodule |
| Triton | pinned LLVM build downloaded or built |

## Gotchas

- **Debug builds** that take hours and hundreds of GB.
- **Unlimited parallel links** running out of RAM.
- **Mismatched LLVM versions** between tools and out-of-tree projects.

## Recall
- Q:: CMake flag to build MLIR? ;; A:: -DLLVM_ENABLE_PROJECTS=mlir.
- Q:: Which linker speeds up LLVM links? ;; A:: lld (-DLLVM_ENABLE_LLD=ON).
- Q:: How do you run MLIR's tests? ;; A:: ninja check-mlir.
- Q:: What limits parallel LLVM linking? ;; A:: RAM; set LLVM_PARALLEL_LINK_JOBS.
- Q:: Build type for daily development? ;; A:: RelWithDebInfo or Release with assertions enabled.

## You can now…
- [ ] Configure a fast LLVM/MLIR development build.
- [ ] Explain assertions, build types and why lld/ccache/Ninja matter.
- [ ] Build an out-of-tree MLIR project against a pinned LLVM.
- [ ] Iterate quickly on one pass with targeted builds and lit tests.

## References
- LLVM documentation: Getting Started, Building LLVM with CMake.
- MLIR documentation: Getting Started, out-of-tree dialect template.
- github.com/Xilinx/mlir-aie build instructions.
