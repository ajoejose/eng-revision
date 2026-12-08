---
title: "Building LLVM and MLIR"
tier: core
crash: 4w
roles: [compiler]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Building LLVM and MLIR

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** Ninja, ccache, lld, RelWithDebInfo with assertions, building mlir-aie, RAM and disk needs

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
- Q:: CMake flag to build MLIR? ;; A:: -DLLVM_ENABLE_PROJECTS=mlir.
- Q:: Which linker speeds up LLVM links? ;; A:: lld (-DLLVM_ENABLE_LLD=ON).
- Q:: How do you run MLIR's tests? ;; A:: ninja check-mlir.
- Q:: What limits parallel LLVM linking? ;; A:: RAM; set LLVM_PARALLEL_LINK_JOBS.
- Q:: Build type for daily development? ;; A:: RelWithDebInfo or Release with assertions enabled.

## You can now…
- [ ] TODO

## References
TODO
