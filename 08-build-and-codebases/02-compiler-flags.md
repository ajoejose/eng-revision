---
title: "Compiler flags"
tier: brief
crash: 4w
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Compiler flags

> **Prereqs:** [compile and link](../01-foundations/04-compile-and-link.md) · **Home of:** compiler flags · **Used by:** [CMake](01-cmake.md), [sanitizers](../09-debugging-profiling/02-sanitizers.md), [vectorisation](../13-compilers/10-vectorization.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Optimisation: `-O0` (debug), `-O2` (standard), `-O3` (more aggressive vectorisation and inlining), `-Os` (size).
- `-march=native` targets the build machine's ISA extensions (fast, not portable); pick an explicit `-march` for distribution.
- **LTO** (`-flto`) optimises across translation units; **PGO** uses profiles from real runs to guide inlining and layout.
- Warnings: `-Wall -Wextra -Werror` (and `-Wconversion`, `-Wshadow`) catch bugs early.
- Debugging and checking: `-g`, `-fsanitize=address,undefined,thread`, `-fno-omit-frame-pointer` for good profiles.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *-O2 vs -O3?* — -O3 adds more aggressive vectorisation, unrolling and inlining; usually faster for numeric code but can grow code and sometimes slow things down. Measure.
2. *What do LTO and PGO do?* — LTO lets the optimiser see the whole program at link time; PGO feeds runtime profiles back to optimise hot paths and code layout.
3. *Why keep frame pointers for profiling?* — Profilers can unwind stacks cheaply and reliably, giving accurate call graphs.

</details>
<!-- p0:end -->

---

<!-- brief page: keep the 2-minute box plus short, complete basics. Drop sections that don't apply. -->

## Why it exists
The same source can run 5× faster or slower, crash on some CPUs, or hide bugs depending on flags. Knowing what each flag does is basic for kernel and compiler engineers, and interviewers ask about `-O3`, `-march`, `-ffast-math`, LTO and PGO.

## Mental model
Flags fall into five groups: **optimisation**, **target**, **floating point**, **diagnostics**, **instrumentation**. Change one group at a time and measure.

## Core concepts
| Group | Flag | Effect |
|---|---|---|
| Optimisation | `-O0` | no optimisation; best debugging |
| | `-O1/-O2` | standard optimisation (`-O2` is the release default) |
| | `-O3` | + more aggressive inlining, unrolling, vectorisation |
| | `-Os/-Oz` | optimise for size |
| | `-flto` / `-flto=thin` | link-time optimisation across TUs |
| | `-fprofile-generate` / `-fprofile-use` | PGO (Clang: `-fprofile-instr-generate/-use`) |
| Target | `-march=native` / `-march=x86-64-v3` / `-mcpu=neoverse-v2` | allowed instruction set |
| | `-mtune=` | scheduling model only (still portable) |
| FP | `-ffast-math` | reassociation, no NaN/Inf, no signed zeros, flush denormals (may link crtfastmath) |
| | `-fno-math-errno`, `-ffp-contract=fast` | narrower relaxations (FMA contraction) |
| Diagnostics | `-Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror` | catch bugs |
| Instrumentation | `-g`, `-fno-omit-frame-pointer`, `-fsanitize=…`, `-pg` | debugging, profiling, checking |
| Code model | `-fPIC`, `-fvisibility=hidden` | shared libraries, smaller symbol tables |

- **PGO steps**: build instrumented → run representative workloads → merge profiles (`llvm-profdata merge`) → rebuild with the profile. Typical gains 10–20% for branchy code (compilers, interpreters); **BOLT** does post-link layout optimisation.
- **LTO**: whole-program inlining and dead-code removal; ThinLTO keeps it parallel and incremental.
- **x86-64 levels**: v2 (SSE4.2), v3 (AVX2, FMA), v4 (AVX-512).
- **Inspecting**: `-###` (driver commands), `-save-temps`, `-Q --help=optimizers` (GCC), `-Rpass=…` remarks (Clang), `-ftime-trace` (Clang build profiling).

## In my work
LLVM/MLIR builds use `-O2` or `-O3` with assertions on (`LLVM_ENABLE_ASSERTIONS=ON`) for development, since assertions catch IR invariant violations. Kernel code for AIE uses target-specific flags for the AIE compiler; host reference code avoids `-ffast-math` so it stays a trustworthy numerical reference.

## Across the industry
| Project | Typical release flags |
|---|---|
| Linux distros | `-O2 -fstack-protector-strong -D_FORTIFY_SOURCE=2`, generic `-march` |
| Chrome, LLVM toolchains | ThinLTO + PGO (+ BOLT for Clang) |
| HPC codes | `-O3 -march=<cluster CPU>` |

## Gotchas
- `-ffast-math` in one TU can change FP behaviour process-wide (denormal flushing via crtfastmath).
- `-O3` isn't always faster: code bloat can hurt the instruction cache.
- `-march=native` binaries crash with SIGILL on older CPUs.
- Mixing `-fno-exceptions` or different `-std` across TUs/libraries can break ABI.

## Recall
- Q:: Flag for AddressSanitizer? ;; A:: -fsanitize=address.
- Q:: Risk of -march=native in a release binary? ;; A:: It may crash on CPUs lacking those instructions.
- Q:: What does -ffast-math allow? ;; A:: Reassociation and ignoring NaN/Inf/signed-zero rules, so results can change.
- Q:: Flag to get debug info with optimisation? ;; A:: -g with -O2 (RelWithDebInfo).
- Q:: PGO steps? ;; A:: Build instrumented, run representative workloads, rebuild using the profile.

## You can now…
- [ ] Pick optimisation, target and FP flags for a release vs a debug build
- [ ] Run a PGO build
- [ ] Explain what -ffast-math changes

## References
- GCC manual: Optimize Options, x86 Options
- Clang documentation: Profile Guided Optimization, ThinLTO
- LLVM BOLT documentation
