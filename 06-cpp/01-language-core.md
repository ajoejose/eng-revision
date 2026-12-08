---
title: "Language core"
tier: brief
crash: 4w
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Language core

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** types, references, const, scopes, lifetime, ODR, linkage, namespaces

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
- Q:: What does `const int& r = 5;` do? ;; A:: Binds a const reference to a temporary, extending the temporary's lifetime to that of the reference.
- Q:: Where does an object's lifetime begin? ;; A:: When its initialisation (constructor) completes.
- Q:: What does inline mean today? ;; A:: Mainly 'may be defined in several translation units' (ODR exemption), not 'must be inlined'.
- Q:: What is an unnamed namespace for? ;; A:: Giving entities internal linkage.
- Q:: Can a reference be reseated? ;; A:: No.

## You can now…
- [ ] TODO

## References
TODO
