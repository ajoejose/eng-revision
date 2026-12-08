---
title: "Idioms"
tier: brief
crash: 4w
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Idioms

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** pimpl, type erasure, policy-based design, small-buffer optimisation

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- **Pimpl**: hide implementation behind a pointer to a private class, cutting compile dependencies and keeping a stable ABI.
- **Type erasure**: one concrete type wraps any type with a required interface (std::function, std::any): runtime polymorphism without a common base class.
- **Policy-based design**: pass behaviours as template parameters (e.g. allocator, locking policy) for zero-cost customisation.
- **Small-buffer optimisation**: store small objects inline to avoid heap allocation (std::function, SSO strings).
- RAII guards and scope exits keep resource handling correct.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *What does pimpl buy you?* — Faster rebuilds (headers don't expose private members) and ABI stability, at the cost of an indirection and an allocation.
2. *How does type erasure work?* — An internal abstract concept class with a templated model that wraps the real object; the outer class holds a pointer (or small buffer) to it.
3. *Policy-based design vs virtual interfaces?* — Policies are chosen at compile time and inlined; virtual interfaces are chosen at runtime with call overhead.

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
- Q:: Name a std type that uses type erasure. ;; A:: std::function (also std::any, std::shared_ptr's deleter).
- Q:: What does SBO avoid? ;; A:: Heap allocation for small objects.
- Q:: Main cost of pimpl? ;; A:: An extra allocation and pointer indirection.
- Q:: Example of a policy in the standard library? ;; A:: The Allocator template parameter of containers.
- Q:: What is a scope guard? ;; A:: An object that runs a cleanup action when it goes out of scope.

## You can now…
- [ ] TODO

## References
TODO
