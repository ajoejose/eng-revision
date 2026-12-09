---
title: "Coroutines and modules"
tier: brief
crash: none
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Coroutines and modules

> **Prereqs:** [lambdas](06-lambdas.md), [concurrency library](10-concurrency-library.md), [compile and link](../01-foundations/04-compile-and-link.md) · **Home of:** coroutines and modules · **Used by:** [standards C++11 to C++26](16-standards-cpp11-to-cpp26.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- C++20 **coroutines** are functions that can suspend (`co_await`, `co_yield`) and resume later; the compiler turns them into state machines with a heap-allocated frame (often elided).
- Behaviour is defined by a **promise type** and **awaitables**; libraries (or C++23 `std::generator`) supply them.
- Uses: async I/O, generators, pipelines, without callback chains.
- C++20 **modules** replace textual `#include` with compiled interfaces: faster builds, no macro leakage, explicit exports.
- Tooling support for modules is still uneven; check your compiler and build system.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *How does a coroutine differ from a function?* — It can suspend and resume, keeping its state in a coroutine frame instead of the stack.
2. *What does the promise type control?* — How the coroutine starts and ends, what it returns, and what co_yield/co_return do.
3. *Why are modules faster than headers?* — A module interface is compiled once and imported as a binary form instead of re-parsing headers in every translation unit.

</details>
<!-- p0:end -->

---

<!-- brief page: keep the 2-minute box plus short, complete basics. Drop sections that don't apply. -->

## Why it exists
Two C++20 features that change how code is structured. **Coroutines** let asynchronous or lazy code read like straight-line code instead of callback chains. **Modules** replace textual `#include` with compiled interfaces to cut build times and stop macro leakage.

## Mental model
A coroutine is a function the compiler turns into a state machine whose locals live in a **frame**; `co_await` saves the state and returns to the caller; `resume()` continues where it left off.
```
caller ──call──▶ coroutine ──co_await (not ready)──▶ suspend, return to caller
caller/event loop ──handle.resume()──▶ coroutine continues after co_await ──co_return──▶ done
```

## Core concepts
**Coroutines**
- Any function using `co_await`, `co_yield` or `co_return` is a coroutine; its return type's **promise_type** defines behaviour: `get_return_object`, `initial_suspend`, `final_suspend`, `return_value/return_void`, `yield_value`, `unhandled_exception`.
- **Awaitable** protocol: `await_ready()` (skip suspension?), `await_suspend(handle)` (schedule resumption, e.g. register with an I/O reactor), `await_resume()` (result of the `co_await`).
- **Frame**: heap-allocated by default (custom `operator new` in the promise), elided when the compiler can prove the lifetime (HALO).
- **Generators** (C++23 `std::generator<T>`):
```cpp
std::generator<int> iota(int n) { for (int i = 0; i < n; ++i) co_yield i; }
for (int x : iota(5)) use(x);
```
- **Task types** (`task<T>` from libraries such as cppcoro, folly::coro, Asio) for async I/O; C++26 `std::execution` integrates with coroutines.
- Pitfalls: references/pointers captured into a coroutine dangle across suspension; who owns and destroys the handle must be clear.

**Modules**
```cpp
// math.cppm
export module math;
export int add(int a, int b) { return a + b; }
// main.cpp
import math;
import std;          // C++23 standard library module
```
- Compiled once into a binary module interface (BMI); importers read it instead of reparsing headers; macros don't leak in or out; only `export`ed names are visible.
- Partitions (`module math:detail;`), header units (`import <vector>;`), global module fragment for legacy includes.
- Build systems must scan dependencies first (CMake 3.28+ with Ninja supports this); compiler support varies.

## In my work
Async host runtimes (submit work to the NPU, await completion, chain the next stage) map naturally onto coroutines, replacing callback chains on completion events. Modules matter less today: LLVM/MLIR and most accelerator toolchains are still header-based C++17.

## Across the industry
| Language | Async model |
|---|---|
| C++20 | stackless coroutines, library-defined tasks |
| Rust | async/await, futures, executors (tokio) |
| Python | asyncio coroutines |
| Go | goroutines (stackful, runtime-scheduled) |

## Gotchas
- A `co_await` on a temporary that holds references to locals of the caller can dangle.
- Forgetting to destroy a suspended coroutine's handle leaks its frame.
- Mixing modules and headers in one project needs careful build configuration; check toolchain support first.

## Recall
- Q:: Three coroutine keywords? ;; A:: co_await, co_yield, co_return.
- Q:: Where is a coroutine's state kept? ;; A:: In a coroutine frame, usually heap-allocated unless the compiler elides it.
- Q:: Which C++23 type gives generators? ;; A:: std::generator.
- Q:: Do macros leak out of modules? ;; A:: No.
- Q:: How do you use a module? ;; A:: import name;

## You can now…
- [ ] Explain promise types and the awaitable protocol
- [ ] Write a generator with co_yield
- [ ] Explain what modules change compared with #include

## References
- cppreference: Coroutines, Modules
- Lewis Baker, Asymmetric Transfer blog series on C++ coroutines
- CMake documentation: cxx_modules
