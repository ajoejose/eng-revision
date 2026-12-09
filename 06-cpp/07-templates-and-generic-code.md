---
title: "Templates and generic code"
tier: core
crash: 1w
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Templates and generic code

> **Prereqs:** [value categories and move](04-value-categories-and-move.md), [compile-time programming](08-compile-time-programming.md) · **Home of:** templates, SFINAE, concepts, CRTP · **Used by:** [STL internals](11-stl-internals.md), kernel template libraries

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

Templates let one piece of code work for many types and compile-time values with no runtime overhead. High-performance libraries rely on them: CUTLASS, Eigen, the AIE API and most kernel libraries generate specialised code per data type and tile size from templates. Interviewers ask about SFINAE vs concepts, CRTP and type traits to gauge real C++ depth.

## Mental model

A cookie cutter. You write the cutter once (the template); the compiler presses out a separate cookie (instantiation) for each dough (type or value) you use. Each cookie is fully specialised, so there's no runtime cost, but many doughs mean many cookies (code size, compile time).

```cpp
template <int TM, int TN, int TK, class T, class Acc>   // compile-time tile sizes and types
void micro_kernel(const T* A, const T* B, Acc* C, int ld) {
  Acc acc[TM][TN] = {};                   // fixed-size register block
  for (int k = 0; k < TK; ++k)
    for (int i = 0; i < TM; ++i)
      for (int j = 0; j < TN; ++j)
        acc[i][j] += Acc(A[i * TK + k]) * Acc(B[k * TN + j]);   // fully unrollable
  for (int i = 0; i < TM; ++i)
    for (int j = 0; j < TN; ++j) C[i * ld + j] += acc[i][j];
}
// micro_kernel<6, 16, 64, float, float>(...)   micro_kernel<4, 8, 32, int8_t, int32_t>(...)
```

**Where the analogy breaks:** the compiler checks a template's body mostly when it's instantiated, so errors can appear far from their cause (concepts fix much of this).

## Core concepts

### 1. Function and class templates, instantiation
Templates are instantiated per argument set where used, so definitions usually live in headers. Explicit instantiation and `extern template` can cut compile time.

### 2. Specialisation and overloading
Full and partial specialisation of class templates (partial not allowed for function templates; overload instead). Overload resolution chooses the most specialised viable candidate.

### 3. SFINAE → if constexpr → concepts → reflection
- **SFINAE** (C++98/11): invalid substitutions remove candidates (`std::enable_if`), with cryptic errors.
- **`if constexpr`** (C++17): compile-time branches inside one function.
- **Concepts** (C++20): named requirements (`template <std::integral T>`, `requires` clauses) with readable errors and overloading by constraints.
- **Static reflection** (C++26): inspect types and generate code at compile time (verify final features).

### 4. Type traits and variadic templates
`<type_traits>` queries and transforms types (`is_trivially_copyable_v`, `remove_cvref_t`, `conditional_t`). Variadic templates take parameter packs; fold expressions (`(args + ...)`) combine them.

### 5. CRTP and static polymorphism
`class Derived : public Base<Derived>` lets the base call derived functions via `static_cast<Derived&>(*this)` with full inlining: used for kernel policies, mixins, and expression templates (Eigen).

### 6. Costs
Compile time and binary size grow with instantiations; error messages can be long. Concepts, `extern template` and limiting instantiation combinations help.

### 🔬 P2: Advanced template topics
Two-phase lookup and dependent names (`typename`, `template` disambiguators), ADL, template template parameters, expression templates, and constexpr-heavy metaprogramming vs reflection.

## In my work

Prompts:
- How does the AIE API use templates for vector widths and accumulator types, and what does that mean for code size per kernel variant?
- When would you choose runtime parameters over template parameters for tile sizes in a kernel library?

## Across the industry

| Library | Template use |
|---|---|
| CUTLASS / CuTe | tile shapes, layouts, data types, pipeline stages as template parameters |
| Eigen | expression templates for lazy evaluation |
| AIE API | vector and accumulator types and sizes |
| Kokkos, RAJA | execution and memory-space policies |

## Gotchas

- **Template bloat** from many tile-size/type combinations.
- **Templates defined in .cpp files** without explicit instantiation (link errors).
- **SFINAE soup** where a concept would be clearer.
- **Forgetting `typename`** for dependent types.

## Recall
- Q:: What does if constexpr do? ;; A:: Discards the untaken branch at compile time, so it needn't be valid for that type.
- Q:: Write a concept for integral types. ;; A:: `template<class T> concept Integral = std::is_integral_v<T>;`
- Q:: What is a fold expression? ;; A:: (args + ...) expands an operator over a parameter pack.
- Q:: What is template bloat? ;; A:: Code size growth from many instantiations.
- Q:: What does SFINAE stand for? ;; A:: Substitution failure is not an error.

## You can now…
- [ ] Write function and class templates with compile-time parameters.
- [ ] Explain the evolution SFINAE → if constexpr → concepts.
- [ ] Use type traits, variadic templates and fold expressions.
- [ ] Explain CRTP and when to use static polymorphism.

## References
- D. Vandevoorde, N. Josuttis, D. Gregor, *C++ Templates: The Complete Guide* (2nd ed.).
- cppreference.com: constraints and concepts, SFINAE.
- NVIDIA CUTLASS / CuTe documentation.
