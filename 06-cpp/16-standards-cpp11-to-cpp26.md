---
title: "What each standard added (C++11 → C++26)"
tier: brief
crash: 4w
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# What each standard added (C++11 → C++26)

> **Prereqs:** none (index page) · **Home of:** the C++11 → C++26 timeline · **Used by:** every C++ page, [C++ question bank](../18-interview/02-cpp-question-bank.md)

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
Interviewers ask "which standard added X?" and codebases pin a standard. This page is the index: learn each feature on its topic page, use the tables here to know when it arrived and how features evolved.

## Mental model
Two big releases with smaller ones in between: **C++11** (modern C++) and **C++20** (concepts, ranges, coroutines, modules); C++26 is the next big one (reflection, contracts, execution, simd).
```
C++11 ━━ C++14 ─ C++17 ━ C++20 ━━ C++23 ─ C++26 ━━
 big     small   medium   big      medium   big
```

## Core concepts
**C++11**
| Feature | Page |
|---|---|
| move semantics, rvalue refs, `std::move/forward` | [04](04-value-categories-and-move.md) |
| `auto`, `decltype`, range-for, `nullptr`, `enum class`, uniform init | [01](01-language-core.md) |
| lambdas | [06](06-lambdas.md) |
| `unique_ptr`, `shared_ptr`, `weak_ptr` | [03](03-classes-and-raii.md) |
| variadic templates, `static_assert`, `constexpr` (v1) | [07](07-templates-and-generic-code.md), [08](08-compile-time-programming.md) |
| memory model, `atomic`, `thread`, `mutex`, `future` | [09](09-memory-model-and-atomics.md), [10](10-concurrency-library.md) |
| `unordered_map`, `array`, `tuple`, `noexcept`, `override/final`, `= default/delete` | [11](11-stl-internals.md), [02](02-error-handling.md) |

**C++14**: generic lambdas, init-capture ([06](06-lambdas.md)); relaxed constexpr ([08](08-compile-time-programming.md)); `make_unique`; variable templates; `auto` return deduction; binary literals and digit separators; `shared_timed_mutex`.

**C++17**
| Feature | Page |
|---|---|
| structured bindings, `if/switch` with initialiser, guaranteed copy elision | [01](01-language-core.md), [04](04-value-categories-and-move.md) |
| `if constexpr`, fold expressions, CTAD, `inline` variables | [07](07-templates-and-generic-code.md), [08](08-compile-time-programming.md) |
| `optional`, `variant`, `any`, `string_view` | [12](12-modern-library.md) |
| parallel algorithms, `filesystem`, `shared_mutex`, `scoped_lock` | [10](10-concurrency-library.md) |
| `[[nodiscard]]`, `[[maybe_unused]]`, `[[fallthrough]]` | [02](02-error-handling.md) |

**C++20**
| Feature | Page |
|---|---|
| concepts, `requires` | [07](07-templates-and-generic-code.md) |
| ranges, `span`, `format`, `<bit>` | [12](12-modern-library.md) |
| coroutines, modules | [15](15-coroutines-and-modules.md) |
| `<=>`, designated initialisers | [01](01-language-core.md) |
| `consteval`, `constinit`, constexpr allocation | [08](08-compile-time-programming.md) |
| `jthread`, `latch`, `barrier`, `semaphore`, `atomic::wait`, `atomic_ref` | [10](10-concurrency-library.md), [09](09-memory-model-and-atomics.md) |
| template lambdas | [06](06-lambdas.md) |

**C++23**: deducing `this` ([06](06-lambdas.md), [14](14-idioms.md)); `expected` ([02](02-error-handling.md)); `mdspan`, `print`, `flat_map`, `ranges::to`, `zip`, `byteswap` ([12](12-modern-library.md)); `stacktrace`; `move_only_function`; `if consteval`; `start_lifetime_as` ([13](13-undefined-behaviour-and-performance.md)); `std::unreachable`.

**C++26**: static reflection (`std::meta`, `^^T`) ([07](07-templates-and-generic-code.md)); contracts (`pre`, `post`, `contract_assert`); `std::execution` senders/receivers ([10](10-concurrency-library.md)); `std::simd`; `<linalg>`; hazard pointers and RCU ([09](09-memory-model-and-atomics.md)); `#embed`; pack indexing; saturation arithmetic `add_sat` and friends ([13](13-undefined-behaviour-and-performance.md)); erroneous behaviour for uninitialised reads; `inplace_vector`; `hive`; `function_ref`; `submdspan`; `= delete("reason")`; placeholder `_`.

**Evolution timelines**
- constexpr: 11 one-liner → 14 loops → 17 `if constexpr`/lambdas → 20 allocation, virtual, consteval → 26 exceptions, reflection.
- Generic code: 11 SFINAE + variadics → 17 `if constexpr`, folds → 20 concepts → 26 reflection, pack indexing.
- Concurrency: 11 thread/mutex/atomic → 17 parallel algorithms → 20 jthread, latch/barrier, atomic wait → 26 execution, hazard pointers, RCU.
- Error handling: exceptions → 17 `optional` → 23 `expected` → 26 contracts.

## In my work
LLVM requires C++17 for its codebase; MLIR-based projects follow. Vendor toolchains for accelerators (AIE compilers, device-side code) may lag the host compiler, so check which standard the kernel compiler supports before using C++20 features in kernel code.

## Across the industry
| Project | Standard (as of late 2026, check current) |
|---|---|
| LLVM / MLIR | C++17 |
| PyTorch | C++17 |
| CUTLASS 3.x / 4.x | C++17 |
| Chromium | C++20 |

## Gotchas
- "Supports C++20" rarely means every feature; check compiler support tables (modules especially).
- Some features were adopted then fixed by defect reports applied retroactively.

## Recall
- Q:: Which standard added if constexpr? ;; A:: C++17.
- Q:: Which standard added concepts? ;; A:: C++20.
- Q:: Which standard added std::expected and mdspan? ;; A:: C++23.
- Q:: Which standard added make_unique? ;; A:: C++14.
- Q:: Which standard added structured bindings? ;; A:: C++17.
- Q:: Which standard is expected to add static reflection? ;; A:: C++26.

## You can now…
- [ ] Say which standard added any common feature
- [ ] Trace constexpr, generic-code, concurrency and error-handling evolution
- [ ] Check whether a toolchain supports a feature before using it

## References
- cppreference: C++11, C++14, C++17, C++20, C++23, C++26 pages and compiler support tables
- Herb Sutter's trip reports (herbsutter.com)
- LLVM Coding Standards: C++ standard versions
