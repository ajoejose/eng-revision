---
title: "Templates and generic code"
tier: core
crash: 1w
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Templates and generic code

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** SFINAE → if constexpr → concepts → reflection, CRTP, type traits, variadics

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Templates generate code per set of arguments at compile time: zero runtime overhead, longer compiles, larger binaries.
- Constraining templates evolved: **SFINAE** (`enable_if`) → `if constexpr` (C++17 branches) → **concepts** and `requires` (C++20) → static reflection (C++26).
- **CRTP** (`class D : Base<D>`) gives static polymorphism without virtual calls.
- **Type traits** query and transform types (`is_integral`, `remove_cvref`); **variadic templates** and fold expressions handle any number of arguments.
- Templates must usually be defined in headers because each instantiation needs the definition.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *SFINAE vs concepts?* — SFINAE removes overloads when substitution fails, giving cryptic errors; concepts state requirements directly, giving readable constraints and error messages.
2. *What is CRTP for?* — Static polymorphism: the base calls derived methods through `static_cast<Derived*>(this)`, with inlining and no vtable.
3. *Why are templates in headers?* — The compiler instantiates them where they're used, so it needs the full definition in that translation unit (unless explicitly instantiated).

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
- Q:: What does if constexpr do? ;; A:: Discards the untaken branch at compile time, so it needn't be valid for that type.
- Q:: Write a concept for integral types. ;; A:: `template<class T> concept Integral = std::is_integral_v<T>;`
- Q:: What is a fold expression? ;; A:: (args + ...) expands an operator over a parameter pack.
- Q:: What is template bloat? ;; A:: Code size growth from many instantiations.
- Q:: What does SFINAE stand for? ;; A:: Substitution failure is not an error.

## You can now…
- [ ] TODO

## References
TODO
