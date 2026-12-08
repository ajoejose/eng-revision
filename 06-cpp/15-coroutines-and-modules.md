---
title: "Coroutines and modules"
tier: brief
crash: none
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Coroutines and modules

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** coroutine mechanics and promise types, modules vs headers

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
- Q:: Three coroutine keywords? ;; A:: co_await, co_yield, co_return.
- Q:: Where is a coroutine's state kept? ;; A:: In a coroutine frame, usually heap-allocated unless the compiler elides it.
- Q:: Which C++23 type gives generators? ;; A:: std::generator.
- Q:: Do macros leak out of modules? ;; A:: No.
- Q:: How do you use a module? ;; A:: import name;

## You can now…
- [ ] TODO

## References
TODO
