---
title: "Compiler flags"
tier: brief
crash: 4w
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Compiler flags

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** -O levels, -march, LTO, PGO, warnings, sanitizer flags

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
- Q:: Flag for AddressSanitizer? ;; A:: -fsanitize=address.
- Q:: Risk of -march=native in a release binary? ;; A:: It may crash on CPUs lacking those instructions.
- Q:: What does -ffast-math allow? ;; A:: Reassociation and ignoring NaN/Inf/signed-zero rules, so results can change.
- Q:: Flag to get debug info with optimisation? ;; A:: -g with -O2 (RelWithDebInfo).
- Q:: PGO steps? ;; A:: Build instrumented, run representative workloads, rebuild using the profile.

## You can now…
- [ ] TODO

## References
TODO
