---
title: "Lambdas and functional style"
tier: brief
crash: 1w
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Lambdas and functional style

> **Prereqs:** [classes and RAII](03-classes-and-raii.md), [value categories and move](04-value-categories-and-move.md) · **Home of:** lambdas and std::function · **Used by:** [templates and generic code](07-templates-and-generic-code.md), [STL internals](11-stl-internals.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- A lambda is an unnamed class with `operator()`; captures become its members.
- Capture by value `[=]`/`[x]` copies; by reference `[&]`/`[&x]` aliases (beware dangling references when the lambda outlives the scope).
- C++14 added **generic lambdas** (`auto` parameters) and **init-capture** (`[p = std::move(ptr)]`); C++20 added template parameter lists.
- `std::function` type-erases any callable but may allocate and adds an indirect call; prefer templates or `auto` parameters in hot code.
- Mutable lambdas can modify their by-value copies; stateless lambdas convert to function pointers.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *What is a lambda under the hood?* — A compiler-generated class with captured variables as members and an operator() containing the body.
2. *Why can [&] be dangerous?* — If the lambda outlives the enclosing scope (stored or run asynchronously), its references dangle.
3. *When avoid std::function?* — In hot paths: it can heap-allocate and blocks inlining; use a template parameter instead.

</details>
<!-- p0:end -->

---

<!-- brief page: keep the 2-minute box plus short, complete basics. Drop sections that don't apply. -->

## Why it exists
Algorithms, callbacks, thread functions and pass pipelines all need small bits of code passed as values. Before C++11 that meant writing a functor class by hand; lambdas generate it for you.

## Mental model
```cpp
int k = 3;
auto f = [k, &sum](int x) { sum += x * k; };
// compiler writes roughly:
struct __lambda { int k; int& sum; void operator()(int x) const { sum += x * k; } };
```
Captures are members, the body is `operator()` (const by default), and every lambda has its own unique type.

## Core concepts
**Captures.** `[x]` copy, `[&x]` reference, `[=]` / `[&]` defaults, `[this]` pointer to the object, `[*this]` copy of the object (C++17), `[p = std::move(ptr)]` init-capture (C++14).

**Evolution by standard.**
| Std | Added |
|---|---|
| C++11 | lambdas |
| C++14 | generic (`auto` params), init-capture, deduced return |
| C++17 | `constexpr` lambdas, `[*this]` |
| C++20 | template parameter lists `[]<typename T>(T x)`, default-constructible stateless lambdas, lambdas in unevaluated contexts, `[=, this]` |
| C++23 | deducing `this` lets a lambda recurse: `[](this auto self, int n)` |

**mutable.** Removes the const on `operator()` so by-value captures can change (the copy inside the lambda, not the original).

**Function pointers.** Capture-less lambdas convert to plain function pointers (useful for C APIs); capturing ones don't.

**std::function.** Type-erases any callable with a given signature; may heap-allocate large captures and adds an indirect call that blocks inlining. Alternatives: template parameter (`template<class F> void run(F f)`), `auto` parameter, `function_ref`-style views (C++26 `std::function_ref`), `std::move_only_function` (C++23) for move-only captures.

## In my work
Compiler code uses lambdas heavily: MLIR's `walk([&](Operation* op){...})`, pattern callbacks, and `llvm::function_ref` for non-owning callbacks. The rule there matches the one above: `function_ref` for a callback used during the call, `std::function` only when it must be stored.

## Across the industry
| Language | Closure | Capture default |
|---|---|---|
| C++ | lambda, explicit capture list | none (must say) |
| Python | lambda / nested def | by reference to the variable (late binding) |
| Rust | closures, `move` keyword | borrow, inferred |

## Gotchas
- `[&]` in a lambda stored for later or run on another thread dangles.
- `[=]` in a member function before C++20 captured `this` implicitly, so it wasn't a copy of the object.
- Each lambda has a distinct type; two identical lambdas aren't the same type.
- Recursive lambdas need deducing this (C++23) or a `std::function`/Y-combinator before that.

## Recall
- Q:: How do you move a unique_ptr into a lambda? ;; A:: Init-capture: [p = std::move(ptr)].
- Q:: What makes a lambda generic? ;; A:: auto parameters (C++14).
- Q:: Can a capturing lambda convert to a function pointer? ;; A:: No, only capture-less lambdas.
- Q:: What does mutable do on a lambda? ;; A:: Allows modifying its by-value captures.
- Q:: What does [this] capture? ;; A:: The this pointer (by reference to the object); [*this] copies the object (C++17).

## You can now…
- [ ] Explain what the compiler generates for a capturing lambda
- [ ] Choose between template parameter, function_ref and std::function
- [ ] Use init-capture to move a unique_ptr into a lambda

## References
- cppreference: Lambda expressions
- Scott Meyers, *Effective Modern C++*, items 31–34
- LLVM Programmer's Manual: function_ref
