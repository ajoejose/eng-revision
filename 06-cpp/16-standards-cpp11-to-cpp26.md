---
title: "What each standard added (C++11 → C++26)"
tier: brief
crash: 4w
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# What each standard added (C++11 → C++26)

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** one table per standard: every feature, a one-line summary and a link to its topic page; feature-evolution timelines

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- **C++11** (modern C++): move semantics, auto, lambdas, smart pointers, constexpr, variadic templates, memory model and threads.
- **C++14**: generic lambdas, init-capture, relaxed constexpr, make_unique. **C++17**: structured bindings, if constexpr, fold expressions, optional/variant/string_view, filesystem, parallel algorithms.
- **C++20** (the other big one): concepts, ranges, coroutines, modules, <=>, consteval, span, format, jthread, latch/barrier.
- **C++23**: deducing this, expected, mdspan, print, flat_map, stacktrace. **C++26**: static reflection, contracts, std::execution, std::simd, linalg, hazard pointers and RCU, #embed, pack indexing, saturation arithmetic.
- Each feature links to its topic page; learn by topic, use this page to know when something arrived.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Biggest features of C++11?* — Move semantics, lambdas, auto, smart pointers, constexpr, variadic templates, and the memory model with std::thread and atomics.
2. *Biggest features of C++20?* — Concepts, ranges, coroutines, modules and the spaceship operator.
3. *What does C++26 add for performance code?* — std::simd for portable SIMD, std::execution for async, linalg, and static reflection for code generation.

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
- Q:: Which standard added if constexpr? ;; A:: C++17.
- Q:: Which standard added concepts? ;; A:: C++20.
- Q:: Which standard added std::expected and mdspan? ;; A:: C++23.
- Q:: Which standard added make_unique? ;; A:: C++14.
- Q:: Which standard added structured bindings? ;; A:: C++17.
- Q:: Which standard is expected to add static reflection? ;; A:: C++26.

## You can now…
- [ ] TODO

## References
TODO
