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

> **Prereqs:** none (index page) · **Home of:** the C++11 → C++26 timeline, feature-evolution timelines, feature-test macros, choosing a standard for a project · **Used by:** every C++ page, [C++ question bank](../18-interview/02-cpp-question-bank.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- **C++11** (modern C++): move semantics, `auto`, lambdas, smart pointers, `constexpr`, variadic templates, `nullptr`, `enum class`, the memory model, `std::thread` and atomics, `unordered_map`.
- **C++14** (polish): generic lambdas, init-capture, relaxed `constexpr`, `make_unique`. **C++17** (big library release): structured bindings, `if constexpr`, folds, CTAD, guaranteed copy elision, `optional`/`variant`/`string_view`, `filesystem`, parallel algorithms, `shared_mutex`.
- **C++20** (the other big one): **concepts, ranges, coroutines, modules**, `<=>`, `consteval`/`constinit`, constexpr allocation, `span`, `format`, `<bit>`, `jthread`, latch/barrier/semaphore, `atomic::wait`.
- **C++23**: deducing `this`, `expected`, `mdspan`, `print`, `flat_map`, `generator`, `stacktrace`, `move_only_function`, `if consteval`, `start_lifetime_as`, `<stdfloat>`, `import std`.
- **C++26** (big): **static reflection, contracts, `std::execution`**, `std::simd`, `<linalg>`, hazard pointers and RCU, `#embed`, pack indexing, saturation arithmetic, erroneous behaviour, hardened library, `inplace_vector`, `hive`, `function_ref`.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Biggest features of C++11?* — Move semantics and rvalue references, lambdas, `auto`/`decltype`, smart pointers, `constexpr`, variadic templates, and a memory model with `std::thread`, mutexes and atomics. It turned C++ into "modern C++".
2. *Biggest features of C++20?* — Concepts (constrained templates), ranges (composable lazy algorithms), coroutines (suspendable functions), modules (compiled interfaces) and the spaceship operator, plus `span`, `format` and `jthread`.
3. *What does C++26 add for performance and systems code?* — Static reflection (code generation without macros), contracts, `std::execution` for structured async, `std::simd` for portable vectors, `<linalg>` over `mdspan`, hazard pointers and RCU for lock-free reclamation, saturation arithmetic and a hardened standard library.

</details>
<!-- p0:end -->

---

## Why it exists

Interviewers ask "which standard added X?", codebases pin a standard (LLVM: C++17), and vendor toolchains for accelerators often lag the host compiler. Knowing when a feature arrived tells you whether you can use it in a given codebase and why older code looks the way it does (SFINAE before concepts, `std::bind` before lambdas, `boost::optional` before `std::optional`). This page is the index: learn each feature on its topic page, and use the tables here for timing and evolution.

## Mental model

A three-year train since C++14: whatever is ready ships. Big and small releases alternate.

```
 C++98/03 ━━━━━━━━━━━━━ C++11 ━ C++14 ─ C++17 ━ C++20 ━━ C++23 ─ C++26 ━━
 (the old language)      big     small   medium   big      medium   big
```

## Core concepts

### C++11: modern C++

| Feature | One line | Page |
|---|---|---|
| rvalue references, move semantics, `std::move`/`forward` | steal resources from temporaries | [04](04-value-categories-and-move.md) |
| `auto`, `decltype`, range-for, `nullptr`, `enum class`, brace init, `static_assert` | safer, shorter declarations | [01](01-language-core.md) |
| lambdas | inline function objects with captures | [07](07-lambdas.md) |
| `unique_ptr`, `shared_ptr`, `weak_ptr` (`auto_ptr` deprecated) | ownership in types | [05](05-smart-pointers-and-ownership.md) |
| `= default`, `= delete`, `override`, `final`, delegating ctors, `noexcept` | control special members and overriding | [03](03-classes-and-raii.md), [02](02-error-handling.md) |
| variadic templates, alias templates (`using`), `<type_traits>` | generic code over packs | [08](08-templates-and-generic-code.md) |
| `constexpr` (one `return`) | compile-time functions | [09](09-compile-time-programming.md) |
| memory model, `std::atomic`, `std::thread`, `mutex`, `condition_variable`, `future`, `thread_local` | portable concurrency | [10](10-memory-model-and-atomics.md), [11](11-concurrency-library.md) |
| `unordered_map/set`, `array`, `tuple`, `forward_list`, `emplace` | new containers, in-place construction | [12](12-stl-internals.md) |
| `std::function`, `std::bind`, `<chrono>`, `<random>`, `<regex>` | library basics | [07](07-lambdas.md) |
| user-defined literals, raw strings, `char16_t/32_t` | | |

### C++14: polish

| Feature | Page |
|---|---|
| generic lambdas (`auto` params), init-capture `[p = std::move(x)]` | [07](07-lambdas.md) |
| relaxed `constexpr` (loops, locals) | [09](09-compile-time-programming.md) |
| `auto` return type deduction, `decltype(auto)` | [01](01-language-core.md) |
| `std::make_unique` | [05](05-smart-pointers-and-ownership.md) |
| variable templates, binary literals `0b1010`, digit separators `1'000'000` | [08](08-templates-and-generic-code.md) |
| `std::shared_timed_mutex`, `std::exchange`, heterogeneous lookup in ordered containers (`std::less<>`) | [11](11-concurrency-library.md), [12](12-stl-internals.md) |

### C++17: the big library release

| Feature | Page |
|---|---|
| structured bindings, `if`/`switch` with initialiser, `inline` variables, nested namespaces `a::b::c` | [01](01-language-core.md) |
| guaranteed copy elision | [04](04-value-categories-and-move.md) |
| `if constexpr`, fold expressions, CTAD, `auto` NTTPs | [08](08-templates-and-generic-code.md) |
| constexpr lambdas, `[*this]` | [07](07-lambdas.md) |
| `optional`, `variant`, `any`, `string_view`, `std::byte` | [13](13-modern-library.md) |
| parallel algorithms (`std::execution::par`), `shared_mutex`, `scoped_lock`, `hardware_destructive_interference_size` | [11](11-concurrency-library.md), [10](10-memory-model-and-atomics.md) |
| `std::pmr`, node handles (`extract`/`merge`), `try_emplace`, `insert_or_assign` | [12](12-stl-internals.md) |
| `noexcept` in the type system, `[[nodiscard]]`, `[[maybe_unused]]`, `[[fallthrough]]` | [02](02-error-handling.md) |
| over-aligned `new`, `std::launder`, `filesystem`, `to_chars`/`from_chars` | [06](06-object-model-and-abi.md), [14](14-undefined-behaviour-and-performance.md) |
| evaluation-order fixes (`<<`, `=`, `.`, `[]`) | [14](14-undefined-behaviour-and-performance.md) |

### C++20: the other big one

| Feature | Page |
|---|---|
| **concepts**, `requires`, abbreviated templates | [08](08-templates-and-generic-code.md) |
| **ranges** and views, `span`, `format`, `<bit>` (`bit_cast`, `popcount`), `std::endian` | [13](13-modern-library.md) |
| **coroutines**, **modules** | [16](16-coroutines-and-modules.md) |
| `<=>` and defaulted comparisons, designated initialisers, `[[likely]]`, `using enum` | [03](03-classes-and-raii.md), [01](01-language-core.md) |
| `consteval`, `constinit`, constexpr `new`/`vector`/`string`/virtual, `is_constant_evaluated` | [09](09-compile-time-programming.md) |
| template lambdas, `[=, this]`, lambdas in unevaluated contexts, pack captures | [07](07-lambdas.md) |
| class-type NTTPs, CTAD for aggregates and aliases | [08](08-templates-and-generic-code.md) |
| `jthread`, `stop_token`, `latch`, `barrier`, `counting_semaphore`, `atomic::wait/notify`, `atomic_ref`, `atomic<shared_ptr>`, `atomic<float>::fetch_add` | [11](11-concurrency-library.md), [10](10-memory-model-and-atomics.md), [05](05-smart-pointers-and-ownership.md) |
| `[[no_unique_address]]`, implicit object creation, two's-complement signed integers, `std::assume_aligned`, `make_unique_for_overwrite`, `std::midpoint`, `std::cmp_less`, `std::erase_if`, `contains()` | [06](06-object-model-and-abi.md), [14](14-undefined-behaviour-and-performance.md), [01](01-language-core.md), [12](12-stl-internals.md) |
| `<numbers>` (π, e), calendar and time zones in `<chrono>`, `std::source_location` | |

### C++23

| Feature | Page |
|---|---|
| deducing `this` (explicit object parameter) | [03](03-classes-and-raii.md), [07](07-lambdas.md), [08](08-templates-and-generic-code.md) |
| `std::expected`, monadic `optional` | [02](02-error-handling.md), [13](13-modern-library.md) |
| `mdspan`, multidimensional `operator[]`, `print`, `ranges::to`, `zip`, `enumerate`, `chunk`, `slide`, `byteswap`, `<stdfloat>` | [13](13-modern-library.md) |
| `flat_map`/`flat_set` | [12](12-stl-internals.md) |
| `std::generator`, `import std` | [16](16-coroutines-and-modules.md) |
| `move_only_function`, static `operator()` | [07](07-lambdas.md) |
| `if consteval`, more constexpr (`unique_ptr`, `<cmath>`) | [09](09-compile-time-programming.md) |
| `start_lifetime_as`, `std::unreachable`, `[[assume]]`, `out_ptr` | [14](14-undefined-behaviour-and-performance.md), [05](05-smart-pointers-and-ownership.md) |
| `std::stacktrace`, `std::to_underlying`, `forward_like`, `uz` literals | [04](04-value-categories-and-move.md) |

### C++26

| Feature | Page |
|---|---|
| **static reflection** (`^^T`, `std::meta`, splicers `[: :]`), expansion statements (`template for`), `define_static_array` | [08](08-templates-and-generic-code.md), [09](09-compile-time-programming.md) |
| **contracts** (`pre`, `post`, `contract_assert`) | [02](02-error-handling.md) |
| **`std::execution`** (senders/receivers) | [11](11-concurrency-library.md) |
| `std::simd`, `<linalg>`, `submdspan` | [13](13-modern-library.md) |
| hazard pointers, RCU, `memory_order_consume` deprecated | [10](10-memory-model-and-atomics.md), [05](05-smart-pointers-and-ownership.md) |
| erroneous behaviour for uninitialised reads, `[[indeterminate]]`, trivial infinite loops not UB, hardened standard library | [14](14-undefined-behaviour-and-performance.md), [01](01-language-core.md) |
| saturation arithmetic (`add_sat`, `sub_sat`, `mul_sat`, `div_sat`, `saturate_cast`) | [14](14-undefined-behaviour-and-performance.md) |
| `inplace_vector`, `hive` | [12](12-stl-internals.md) |
| `function_ref`, `optional<T&>` | [07](07-lambdas.md), [13](13-modern-library.md) |
| constexpr exceptions and placement new, `#embed`, pack indexing `Ts...[0]`, `= delete("reason")`, placeholder `_`, user-generated `static_assert` messages | [09](09-compile-time-programming.md), [08](08-templates-and-generic-code.md) |

### Evolution timelines

| Theme | 11 | 14 | 17 | 20 | 23 | 26 |
|---|---|---|---|---|---|---|
| **compile time** | `constexpr` one-liner | loops, locals | `if constexpr`, constexpr lambdas | allocation, virtual, `consteval`, `constinit` | `if consteval`, `<cmath>` | exceptions, reflection |
| **generic code** | SFINAE + variadics | variable templates | `if constexpr`, folds, CTAD | concepts | deducing `this` | reflection, pack indexing |
| **ownership** | `unique_ptr`, `shared_ptr`, move | `make_unique` | guaranteed elision, `pmr` | `atomic<shared_ptr>` | `out_ptr` | hazard pointers, RCU |
| **concurrency** | thread, mutex, atomic, future | `shared_timed_mutex` | parallel algorithms, `scoped_lock` | `jthread`, latch/barrier, `atomic::wait` | — | `std::execution` |
| **errors** | exceptions, `noexcept` | — | `optional`, `[[nodiscard]]` | — | `expected` | contracts |
| **views & data** | `array` | — | `string_view` | `span`, ranges | `mdspan`, `print` | `simd`, `linalg`, `submdspan` |
| **safety** | — | — | evaluation order | two's complement | `start_lifetime_as` | erroneous behaviour, hardened library |

### Feature-test macros: check, don't guess

"Supports C++20" rarely means every feature. Since C++20, `<version>` defines a macro per feature (`__cpp_concepts`, `__cpp_lib_expected`, `__cpp_lib_mdspan`), so code and build scripts can test what the toolchain really provides:

```cpp
#include <version>
#if defined(__cpp_lib_expected)
  #include <expected>
#else
  #include "tl/expected.hpp"      // fallback library
#endif
```

The lab prints a report for 18 features. On the build VM: GCC 13 with libstdc++ 13 has concepts, coroutines, ranges, `format`, `jthread`, `expected` and `move_only_function`, but not `mdspan`, `print`, `generator`, `flat_map`, `ranges::to` or deducing `this`; Clang 18 with the same libstdc++ additionally *lacks* `expected` (libstdc++ 13 gates it on a concepts version Clang 18 doesn't report). The compiler and the standard library are separate products with separate support tables.

Rough support levels (check the cppreference compiler-support tables before relying on them *(verify)*):

| Standard | GCC | Clang | MSVC |
|---|---|---|---|
| C++17 complete | 7–9 (library: parallel algorithms need TBB) | 5–7 | VS 2017 15.7+ |
| C++20 mostly | 10–13 (modules usable in 14–15) | 14–17 (modules usable in 16+) | VS 2019 16.10+ |
| C++23 mostly | 13–15 | 17–19 | VS 2022 17.x |
| C++26 features | arriving from GCC 14–16 | arriving from Clang 18–20 | arriving |

## In my work

LLVM and MLIR require C++17 (since LLVM 16), so MLIR-based compilers (IREE, MLIR-AIE, Triton's backend) are written in C++17, with C++20 features creeping in where allowed. Device-side toolchains for accelerators may support an older or partial standard than the host compiler, and kernel code often avoids exceptions, RTTI and heap allocation regardless of the standard, so check the kernel compiler's documented support before using `concepts`, `<bit>` or ranges in kernel sources. Host runtimes and tools are free to move faster.

## Across the industry

| Project | Standard (as of late 2026; check current) |
|---|---|
| LLVM / MLIR | C++17 |
| PyTorch | C++17 |
| CUTLASS 3.x / 4.x | C++17 |
| Chromium | C++20 |
| Linux kernel | C (gnu11) and Rust; no C++ |

## Gotchas

- "Supports C++20" in release notes rarely means every feature; modules, `std::format` and ranges arrived late in some libraries.
- The compiler and standard library are separate: Clang with libstdc++ supports what both support.
- `__cplusplus` values: GCC reports `202100L` for `-std=c++23` until its support is complete; test feature macros instead.
- Defect reports apply retroactively (e.g. C++20's aggregate rules, C++23's `static_assert(false)` in templates), so behaviour can change with a compiler upgrade even at the same `-std`.
- Deprecated and removed: `auto_ptr` (removed C++17), `register` (removed C++17), `std::random_shuffle` (removed C++17), `throw()` specs (removed C++20), `memory_order_consume` (deprecated C++26).

## Lab

[`labs/cpp/17_feature_report.cpp`](../labs/cpp/17_feature_report.cpp) prints `__cplusplus`, the compiler and standard-library versions, and whether 18 feature-test macros are defined. Run it with each toolchain you use (host compiler, cross compiler, kernel compiler if it compiles C++).

## Recall
- Q:: Which standard added move semantics and lambdas? ;; A:: C++11.
- Q:: Which standard added make_unique and generic lambdas? ;; A:: C++14.
- Q:: Which standard added if constexpr, structured bindings and std::optional? ;; A:: C++17.
- Q:: Which standard guaranteed copy elision for prvalues? ;; A:: C++17.
- Q:: Which standard added concepts, ranges, coroutines and modules? ;; A:: C++20.
- Q:: Which standard added std::expected, mdspan and deducing this? ;; A:: C++23.
- Q:: Which standard adds static reflection, contracts and std::execution? ;; A:: C++26.
- Q:: How do you check in code whether std::expected is available? ;; A:: Include <version> and test the feature-test macro __cpp_lib_expected.
- Q:: Which standard made signed integers two's complement? ;; A:: C++20 (overflow is still UB).
- Q:: Which C++ standard does LLVM/MLIR require? ;; A:: C++17.

## You can now…
- [ ] Say which standard added any common feature, and where to learn it
- [ ] Trace the evolution of compile-time code, generic code, ownership, concurrency, errors and safety
- [ ] Check a toolchain's real support with feature-test macros
- [ ] Choose a standard for a project given its toolchains

## References
- cppreference: C++11 … C++26 pages and the compiler support tables
- H. Sutter's trip reports (herbsutter.com); P2000 (direction for ISO C++)
- LLVM Coding Standards: language and compiler requirements
