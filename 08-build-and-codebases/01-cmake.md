---
title: "Modern CMake"
tier: brief
crash: 4w
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Modern CMake

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** targets, target_* commands, FetchContent, toolchain files, cross-compilation

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Modern CMake is **target-based**: create targets (`add_library`, `add_executable`) and attach properties with `target_include_directories`, `target_link_libraries`, `target_compile_options`.
- **PUBLIC / PRIVATE / INTERFACE** control whether a setting propagates to targets that link yours.
- Configure and build out of source: `cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release && cmake --build build`.
- Dependencies: `find_package` for installed ones, `FetchContent` to download at configure time.
- **Toolchain files** set compilers and sysroots for cross-compiling (e.g. AArch64, embedded); `ctest` runs tests.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *PUBLIC vs PRIVATE vs INTERFACE?* — PRIVATE: used only to build this target. INTERFACE: only for consumers. PUBLIC: both.
2. *Why avoid global include_directories and add_definitions?* — They leak settings to every target; target_* commands keep requirements scoped and propagate them correctly.
3. *How do you cross-compile with CMake?* — Pass a toolchain file (-DCMAKE_TOOLCHAIN_FILE) that sets the target system, compilers and sysroot.

</details>
<!-- p0:end -->

---

<!-- brief page: keep the 2-minute box plus short, complete basics. Drop sections that don't apply. -->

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
- Q:: Command to configure with Ninja in Release? ;; A:: cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release.
- Q:: How do you export compile commands for clangd? ;; A:: -DCMAKE_EXPORT_COMPILE_COMMANDS=ON.
- Q:: What does FetchContent do? ;; A:: Downloads and adds a dependency's source at configure time.
- Q:: How do you run tests? ;; A:: ctest --test-dir build.
- Q:: Build types? ;; A:: Debug, Release, RelWithDebInfo, MinSizeRel.

## You can now…
- [ ] TODO

## References
TODO
