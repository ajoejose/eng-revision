---
title: "Compile-time programming"
tier: brief
crash: 4w
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Compile-time programming

> **Prereqs:** [templates and generic code](07-templates-and-generic-code.md) · **Home of:** constexpr, consteval, constinit · **Used by:** [UB and performance](13-undefined-behaviour-and-performance.md), [vectorisation and registers](../15-kernels-hpc/03-vectorization-and-registers.md)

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
Work done at compile time costs nothing at run time and can't fail in production. For kernels, compile-time constants (tile sizes, vector widths, unroll factors) let the compiler fully unroll, keep arrays in registers and remove bounds checks.

## Mental model
A **constant expression** is evaluated by the compiler's interpreter. `constexpr` means "may run at compile time", `consteval` means "must", and anything not allowed in constant evaluation (UB, I/O) makes it a compile error.

## Core concepts
| Standard | What constexpr functions may do |
|---|---|
| C++11 | single `return` expression |
| C++14 | locals, loops, multiple statements, mutation of locals |
| C++17 | `if constexpr`, constexpr lambdas |
| C++20 | `new`/`delete` (freed before the end), virtual calls, `try`, `std::vector`/`std::string`, `consteval`, `constinit`, `is_constant_evaluated` |
| C++23 | `if consteval`, static constexpr locals, more of `<cmath>` |
| C++26 | constexpr exceptions, more library, static reflection (`std::meta`) operates at compile time |

- **consteval**: immediate functions; every call must be a constant expression.
- **constinit**: guarantees static initialisation (no static-init-order problems), variable stays mutable.
- **static_assert(cond, "msg")**: compile-time checks; C++26 allows user-generated messages.
- **if constexpr**: discard branches per template instantiation.
- **Compile-time tables**: generate a LUT (e.g. for exp approximation) in a constexpr function and store it as `constexpr std::array`.
```cpp
template <int TM, int TN, int TK>
void tile_mm(const bf16* A, const bf16* B, float* C) {
  static_assert(TM * TK * 2 + TK * TN * 2 + TM * TN * 4 <= 32 * 1024, "tiles exceed budget");
  // TM, TN, TK known → full unroll, accumulators in registers
}
```

## In my work
AIE kernels are templated on tile sizes and vector widths so the AIE compiler can schedule fully unrolled VLIW loops; `static_assert` on local-memory budgets catches a bad tiling change at build time instead of as a hang on the device.

## Across the industry
| Language | Compile-time mechanism |
|---|---|
| C++ | constexpr, templates, (C++26) reflection |
| Rust | `const fn`, const generics, macros |
| Triton | `tl.constexpr` parameters specialise kernels |
| Zig | `comptime` |

## Gotchas
- `constexpr` on a variable implies const; on a function it only permits compile-time use.
- A constexpr function called with run-time arguments runs at run time, silently.
- Heavy template/constexpr computation slows builds; measure with `-ftime-trace`.

## Recall
- Q:: What changed for constexpr in C++14? ;; A:: Loops, local variables and multiple statements became allowed.
- Q:: What can constexpr do in C++20? ;; A:: Dynamic allocation (released before the end), virtual calls, try blocks, std::vector and std::string.
- Q:: Purpose of static_assert? ;; A:: Fail compilation if a condition is false.
- Q:: Is constinit const? ;; A:: No.
- Q:: Why does UB in constexpr help testing? ;; A:: The compiler must reject it in constant evaluation.

## You can now…
- [ ] Explain what each standard allowed in constexpr
- [ ] Use consteval, constinit and static_assert correctly
- [ ] Template a kernel on compile-time tile sizes with a budget check

## References
- cppreference: constexpr specifier, consteval, constinit
- Jason Turner, C++ Weekly constexpr episodes
