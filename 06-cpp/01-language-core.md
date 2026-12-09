---
title: "Language core"
tier: brief
crash: 4w
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Language core

> **Prereqs:** [C language](../01-foundations/03-c-language.md) · **Home of:** C++ core language rules · **Used by:** every C++ page

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- C++ adds references, classes, templates, overloading and RAII on top of C's memory model.
- A **reference** is an alias that must be bound at creation and can't be reseated; `const` marks what can't change (read `const` right-to-left).
- Object **lifetime** starts after construction and ends when the destructor starts; using an object outside its lifetime is undefined.
- **ODR** (one definition rule): one definition per program for non-inline functions and variables; `inline` allows identical definitions in several translation units.
- **Linkage**: external (visible across files), internal (`static` or unnamed namespace), none (locals).

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Pointer vs reference?* — A reference must be initialised, can't be null (in valid code) or reseated, and has no arithmetic; a pointer is an object holding an address.
2. *What does the one definition rule say?* — Each non-inline function or variable has exactly one definition in the program; types, templates and inline entities may be defined in several translation units but must be identical.
3. *How do you give a function internal linkage?* — Put it in an unnamed namespace (or mark it static).

</details>
<!-- p0:end -->

---

<!-- brief page: keep the 2-minute box plus short, complete basics. Drop sections that don't apply. -->

## Why it exists
Most C++ bugs and interview traps come from the core rules: what a reference binds to, when an object lives, what's visible across files. Getting these exact prevents dangling references, ODR violations and link errors.

## Mental model
Three questions for any name: **what type** (incl. const and reference-ness), **how long does the object live** (storage duration + lifetime), **who can see it** (scope + linkage).
```
storage duration:  automatic (stack) | static (globals, static locals) | thread | dynamic (new)
linkage:           external (other TUs) | internal (this TU) | none (locals)
```

## Core concepts
- **const**: read right to left: `const int* p` (pointer to const int), `int* const p` (const pointer), `const int* const p` (both). Member functions marked `const` can't modify members (except `mutable`).
- **References**: alias, bound once, never null in valid code. `T&` binds lvalues; `const T&` and `T&&` bind temporaries and extend their lifetime to the reference's scope (not through function returns).
- **Initialisation**: default, value (`T{}` zero-initialises scalars), direct, copy, list (`{}` forbids narrowing), aggregate (designated initialisers in C++20). Uninitialised locals hold indeterminate values (reading is UB; C++26 makes it erroneous behaviour).
- **auto and decltype**: `auto` drops references and top-level const; `auto&`, `const auto&`, `auto&&` keep them; `decltype(auto)` keeps exactly.
- **Lifetime**: begins when initialisation completes, ends when the destructor starts. Temporaries die at the end of the full expression. Static locals are initialised once, thread-safely (C++11).
- **ODR**: exactly one definition of each non-inline function/variable in the program; classes, templates and `inline` functions/variables may be defined in multiple TUs if identical. Violations are often undiagnosed UB.
- **Linkage**: `static` at namespace scope or unnamed namespace → internal; `extern` declares without defining; `extern "C"` turns off name mangling.
- **Namespaces**: avoid collisions; `using namespace` in headers is bad practice; ADL finds functions in argument types' namespaces.
- **Structured bindings** (C++17): `auto [k, v] = *it;`.

## In my work
Header-heavy C++ (MLIR, templates, kernels) makes ODR and linkage matter: a helper defined in a header without `inline` gives duplicate-symbol link errors; two TUs with different `#define`s seen by a template give silent ODR violations that look like miscompiles.

## Across the industry
| Rule | Typical bug |
|---|---|
| Lifetime extension | returning `const T&` to a temporary → dangling |
| ODR | different struct layout per TU via macros → memory corruption |
| Linkage | header function without `inline` → multiple definition error |
| auto | `auto x = vec[0];` copies; `auto& x` was intended |

## Gotchas
- Lifetime extension doesn't apply to a reference member bound in a constructor's initialiser list from a temporary.
- `auto x = {1};` is `std::initializer_list<int>`.
- Most vexing parse: `Widget w();` declares a function; use `Widget w{};`.

## Recall
- Q:: What does `const int& r = 5;` do? ;; A:: Binds a const reference to a temporary, extending the temporary's lifetime to that of the reference.
- Q:: Where does an object's lifetime begin? ;; A:: When its initialisation (constructor) completes.
- Q:: What does inline mean today? ;; A:: Mainly 'may be defined in several translation units' (ODR exemption), not 'must be inlined'.
- Q:: What is an unnamed namespace for? ;; A:: Giving entities internal linkage.
- Q:: Can a reference be reseated? ;; A:: No.

## You can now…
- [ ] Read any const/pointer/reference declaration correctly
- [ ] Explain lifetime extension and where it fails
- [ ] Diagnose ODR and linkage errors

## References
- cppreference: Declarations, Initialization, Object lifetime, Definitions and ODR
- Stroustrup, *A Tour of C++* (3rd ed.)
