---
title: "Compile-time programming"
tier: brief
crash: 4w
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Compile-time programming

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** constexpr evolution, consteval, constinit, static_assert

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- `constexpr` functions can run at compile time when given constant arguments; the allowed subset grew every standard (C++11 one return → C++14 loops → C++20 allocation and virtual calls).
- `consteval` (C++20) forces compile-time evaluation; `constinit` forces static initialisation without making the variable const.
- `static_assert` checks conditions at compile time.
- Uses in kernels: compile-time tile sizes and unroll factors let the compiler fully unroll and keep values in registers.
- Undefined behaviour in a constant expression is a compile error, a handy way to test code.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *constexpr vs consteval?* — constexpr may run at compile or run time; consteval must run at compile time.
2. *Why make tile sizes compile-time constants?* — The compiler can fully unroll loops, size register arrays, and constant-fold index math.
3. *What does constinit solve?* — The static initialisation order fiasco: it guarantees a global is initialised at compile time.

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
- Q:: What changed for constexpr in C++14? ;; A:: Loops, local variables and multiple statements became allowed.
- Q:: What can constexpr do in C++20? ;; A:: Dynamic allocation (released before the end), virtual calls, try blocks, std::vector and std::string.
- Q:: Purpose of static_assert? ;; A:: Fail compilation if a condition is false.
- Q:: Is constinit const? ;; A:: No.
- Q:: Why does UB in constexpr help testing? ;; A:: The compiler must reject it in constant evaluation.

## You can now…
- [ ] TODO

## References
TODO
