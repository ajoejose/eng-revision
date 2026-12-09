---
title: "Modern CMake"
tier: brief
crash: 4w
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Modern CMake

> **Prereqs:** [compile and link](../01-foundations/04-compile-and-link.md) · **Home of:** CMake · **Used by:** [building LLVM and MLIR](03-building-llvm-and-mlir.md), [compiler flags](02-compiler-flags.md)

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
C++ projects (LLVM, MLIR, PyTorch, mlir-aie, XRT) build with CMake. Reading and fixing CMake is daily work: adding a library, linking a dependency, cross-compiling for an Arm target, getting `compile_commands.json` for your editor.

## Mental model
CMake is a **generator**: configure step reads `CMakeLists.txt` and writes Ninja/Make files; build step runs them. Everything is a **target** with properties; `PUBLIC/PRIVATE/INTERFACE` says whether a property is for me, for my users, or both.
```
add_library(core) ──PUBLIC include dir──▶ propagates to anything that links core
                  ──PRIVATE define──────▶ only core's own sources
```

## Core concepts
```cmake
cmake_minimum_required(VERSION 3.20)
project(gemm LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(kernels STATIC src/gemm.cpp)
target_include_directories(kernels PUBLIC include)
target_compile_options(kernels PRIVATE -Wall -Wextra $<$<CONFIG:Release>:-march=x86-64-v3>)

find_package(Threads REQUIRED)
add_executable(bench bench/main.cpp)
target_link_libraries(bench PRIVATE kernels Threads::Threads)

include(FetchContent)
FetchContent_Declare(googletest GIT_REPOSITORY https://github.com/google/googletest GIT_TAG v1.15.2)
FetchContent_MakeAvailable(googletest)
enable_testing()
add_executable(tests test/gemm_test.cpp)
target_link_libraries(tests PRIVATE kernels GTest::gtest_main)
add_test(NAME gemm COMMAND tests)
```
- **Commands**: `cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_EXPORT_COMPILE_COMMANDS=ON`, `cmake --build build -j`, `ctest --test-dir build --output-on-failure`, `cmake --install build --prefix /opt/x`.
- **Cache variables** (`-DFOO=ON`, `option()`); inspect with `ccmake` or `cmake -LAH`; delete `CMakeCache.txt` when switching compilers.
- **Generator expressions** `$<…>` evaluate at generate time (per config, per target).
- **find_package**: config mode (`FooConfig.cmake`, gives imported targets like `Foo::Foo`) or module mode (`FindFoo.cmake`); `CMAKE_PREFIX_PATH` tells it where to look (e.g. `-DMLIR_DIR=…/lib/cmake/mlir`).
- **Toolchain file** for cross-compiling:
```cmake
set(CMAKE_SYSTEM_NAME Linux)
set(CMAKE_SYSTEM_PROCESSOR aarch64)
set(CMAKE_C_COMPILER aarch64-linux-gnu-gcc)
set(CMAKE_CXX_COMPILER aarch64-linux-gnu-g++)
set(CMAKE_SYSROOT /opt/sysroot)
```
  Use with `-DCMAKE_TOOLCHAIN_FILE=aarch64.cmake`.
- **Presets** (`CMakePresets.json`) store configure/build/test settings for a team.

## In my work
Building against a prebuilt LLVM/MLIR uses `find_package(MLIR CONFIG)` with `MLIR_DIR`, then `add_mlir_dialect_library` and TableGen helpers from MLIR's CMake modules. Cross-compiling host apps for Versal's Arm cores uses a toolchain file pointing at the PetaLinux/Yocto sysroot.

## Across the industry
| Tool | Used by |
|---|---|
| CMake | LLVM, PyTorch, most C++ |
| Bazel | Google (XLA, TensorFlow, JAX), some LLVM users |
| Meson | GNOME, Mesa |
| Buck2 | Meta |

## Gotchas
- `include_directories()` / `link_libraries()` (directory-wide) leak settings everywhere; use `target_*`.
- `CMAKE_BUILD_TYPE` is ignored by multi-config generators (Visual Studio, Ninja Multi-Config); use `--config`.
- Changing the compiler needs a fresh build directory.
- `file(GLOB …)` doesn't notice new files until you re-run configure.

## Recall
- Q:: Command to configure with Ninja in Release? ;; A:: cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release.
- Q:: How do you export compile commands for clangd? ;; A:: -DCMAKE_EXPORT_COMPILE_COMMANDS=ON.
- Q:: What does FetchContent do? ;; A:: Downloads and adds a dependency's source at configure time.
- Q:: How do you run tests? ;; A:: ctest --test-dir build.
- Q:: Build types? ;; A:: Debug, Release, RelWithDebInfo, MinSizeRel.

## You can now…
- [ ] Write a target-based CMakeLists with a library, an executable and tests
- [ ] Explain PUBLIC, PRIVATE and INTERFACE
- [ ] Cross-compile with a toolchain file and consume MLIR via find_package

## References
- CMake documentation: cmake-buildsystem(7), cmake-toolchains(7)
- Craig Scott, *Professional CMake*
- MLIR documentation: Creating a dialect / standalone example
