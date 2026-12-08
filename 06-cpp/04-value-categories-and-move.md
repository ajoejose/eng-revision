---
title: "Value categories and move semantics"
tier: core
crash: 72h
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Value categories and move semantics

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** lvalue/prvalue/xvalue, rvalue references, std::move, std::forward, copy elision

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Every expression has a **type** and a **value category**: lvalue (has identity, can't be moved from implicitly), prvalue (a pure temporary value), xvalue (an expiring object). Rvalues = prvalues + xvalues.
- **`std::move` doesn't move.** It's a cast to an rvalue reference (an xvalue). A move happens only if overload resolution then picks a move constructor or move assignment.
- A move constructor steals the source's resources and leaves it **valid but unspecified**. Mark it `noexcept`, or `std::vector` will copy instead of move when it grows.
- `T&&` with deduced `T` is a **forwarding reference**; `std::forward<T>` passes the argument on with its original category.
- C++17 **guarantees copy elision** for prvalues (`return T{...}`); named return value optimisation (NRVO) is allowed but not guaranteed.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *What does std::move actually do?* — Nothing at runtime. It's `static_cast<T&&>`, turning an expression into an xvalue so move overloads become viable.
2. *Why should move constructors be noexcept?* — std::vector reallocation must keep the strong exception guarantee; it uses std::move_if_noexcept, so a throwing move constructor makes it copy instead.
3. *Rvalue reference vs forwarding reference?* — `Widget&&` is an rvalue reference: it binds only to rvalues. `T&&` where T is deduced (or `auto&&`) is a forwarding reference: it binds to anything, and reference collapsing preserves the category for std::forward.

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
- Q:: Is a named rvalue reference an lvalue or an rvalue? ;; A:: An lvalue: anything with a name is an lvalue, so you need std::move or std::forward to pass it on as an rvalue.
- Q:: What happens if you std::move a const object? ;; A:: You get a const rvalue, which can't bind to a move constructor's `T&&`, so the copy constructor is used.
- Q:: State the reference-collapsing rule. ;; A:: Any `&` wins: `& &`, `& &&` and `&& &` collapse to `&`; only `&& &&` collapses to `&&`.
- Q:: Why is `return std::move(local);` usually wrong? ;; A:: It turns the return into an xvalue, which disables NRVO; plain `return local;` already moves implicitly when elision doesn't happen.
- Q:: What state is a moved-from std::vector in? ;; A:: Valid but unspecified (in practice empty); you may destroy it or assign to it.
- Q:: What does C++17 guaranteed copy elision mean? ;; A:: A prvalue initialises the target object directly, so no copy or move constructor is called (or even required to exist).

## You can now…
- [ ] TODO

## References
TODO
