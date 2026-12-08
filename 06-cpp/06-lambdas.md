---
title: "Lambdas and functional style"
tier: brief
crash: 1w
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Lambdas and functional style

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** captures, generic lambdas, init-capture, std::function cost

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
- Q:: How do you move a unique_ptr into a lambda? ;; A:: Init-capture: [p = std::move(ptr)].
- Q:: What makes a lambda generic? ;; A:: auto parameters (C++14).
- Q:: Can a capturing lambda convert to a function pointer? ;; A:: No, only capture-less lambdas.
- Q:: What does mutable do on a lambda? ;; A:: Allows modifying its by-value captures.
- Q:: What does [this] capture? ;; A:: The this pointer (by reference to the object); [*this] copies the object (C++17).

## You can now…
- [ ] TODO

## References
TODO
