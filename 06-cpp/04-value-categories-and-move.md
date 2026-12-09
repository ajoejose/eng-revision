---
title: "Value categories and move semantics"
tier: core
crash: 72h
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Value categories and move semantics

> **Prereqs:** [classes and RAII](03-classes-and-raii.md) · **Home of:** value categories, move semantics, perfect forwarding · **Used by:** [templates](07-templates-and-generic-code.md), [STL internals](11-stl-internals.md)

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

Before C++11, returning or passing large objects meant copies, and containers copied elements when they grew. Move semantics let an object transfer its resources (a heap buffer, a device handle) instead of duplicating them, making value-oriented code fast. Value categories are the rules that decide when moving is allowed. Interviewers use this topic to separate people who use C++ from people who understand it.

## Mental model

Moving house vs building a replica. Copying builds a new identical house; moving hands over the keys and leaves the old address empty but still a valid (unoccupied) address. You're only allowed to take the keys from people who are leaving anyway (temporaries) or who explicitly say they're done (std::move).

```
 expression categories
            glvalue (has identity)      rvalue (can be moved from)
           /                \          /             \
      lvalue               xvalue                prvalue
   (named object)    (std::move(x), expiring)   (temporary, literal, T{})
```

**Where the analogy breaks:** `std::move` doesn't move anything; it only gives permission. The move constructor does the work, if one exists.

## Core concepts

### 1. Value categories
- **lvalue:** has identity, not movable implicitly (`x`, `*p`, `a[i]`).
- **prvalue:** a pure value that initialises an object (`42`, `f()` returning by value, `T{}`).
- **xvalue:** an expiring object with identity (`std::move(x)`, member of an rvalue).
Every named variable is an lvalue, even if its type is an rvalue reference.

### 2. Rvalue references and move operations
`T&&` binds to rvalues. Overloads taking `T&&` (move constructor, move assignment, `push_back(T&&)`) steal resources and leave the source **valid but unspecified**.

### 3. `std::move` and `std::forward`
`std::move(x)` is `static_cast<T&&>(x)`: it turns x into an xvalue. Moving from a `const` object selects the copy constructor (const T&& can't bind to T&&). `std::forward<T>(x)` casts to rvalue only if the original argument was an rvalue.

### 4. Forwarding references and reference collapsing
In `template<class T> void f(T&& x)`, `T&&` is a forwarding reference: it binds to anything. Reference collapsing (`& &`, `& &&`, `&& &` → `&`; `&& &&` → `&&`) preserves the category, and `std::forward<T>` passes it on: the basis of `emplace_back` and factory functions.

### 5. Copy elision
C++17 guarantees elision for prvalues: `T t = T{...}` and `return T{...};` construct directly in place. Named return value optimisation (`return local;`) is allowed but not guaranteed; if it doesn't happen, the return implicitly moves. `return std::move(local);` blocks NRVO.

### 6. noexcept moves
`std::vector` uses `std::move_if_noexcept` when reallocating to keep the strong exception guarantee. If your move constructor isn't `noexcept`, vector copies instead.

### Running example
```cpp
std::vector<std::vector<float>> tiles;
std::vector<float> t(64 * 64);
tiles.push_back(t);             // copies 16 KB
tiles.push_back(std::move(t));  // moves: steals the buffer, t is now empty (valid, unspecified)
tiles.emplace_back(64 * 64);    // constructs in place, no temporary
```

### 🔬 P2: Edge cases
Implicit move on return from more expressions (C++20/23 changes), `auto&&` in range-for, ref-qualified member functions (`&` and `&&` overloads), and `std::move` on members of rvalue objects.

## In my work

Prompts:
- Which runtime types should be move-only (buffers, kernel handles), and why does that prevent bugs?
- Where does a hidden copy of a large host buffer typically appear in host-side accelerator code?

## Across the industry

| | C++ | Rust | Swift |
|---|---|---|---|
| Default on assignment | copy (unless rvalue) | move (copy only for Copy types) | copy-on-write values / references |
| Moved-from object | valid, unspecified | unusable (compile error) | — |

## Gotchas

- **Using an object after moving from it** as if it kept its value.
- **`std::move` on const** silently copies.
- **`return std::move(x)`** disables NRVO.
- **Non-noexcept move constructors** make vector copy.

## Recall
- Q:: Is a named rvalue reference an lvalue or an rvalue? ;; A:: An lvalue: anything with a name is an lvalue, so you need std::move or std::forward to pass it on as an rvalue.
- Q:: What happens if you std::move a const object? ;; A:: You get a const rvalue, which can't bind to a move constructor's `T&&`, so the copy constructor is used.
- Q:: State the reference-collapsing rule. ;; A:: Any `&` wins: `& &`, `& &&` and `&& &` collapse to `&`; only `&& &&` collapses to `&&`.
- Q:: Why is `return std::move(local);` usually wrong? ;; A:: It turns the return into an xvalue, which disables NRVO; plain `return local;` already moves implicitly when elision doesn't happen.
- Q:: What state is a moved-from std::vector in? ;; A:: Valid but unspecified (in practice empty); you may destroy it or assign to it.
- Q:: What does C++17 guaranteed copy elision mean? ;; A:: A prvalue initialises the target object directly, so no copy or move constructor is called (or even required to exist).

## You can now…
- [ ] Classify expressions as lvalue, prvalue or xvalue.
- [ ] Explain what std::move and std::forward do.
- [ ] Explain forwarding references and reference collapsing.
- [ ] Explain copy elision and why noexcept moves matter.

## References
- S. Meyers, *Effective Modern C++*, chapter 5 (rvalue references, move semantics, perfect forwarding).
- cppreference.com: value categories, copy elision.
- C++ Core Guidelines: F.18–F.19, C.66.
