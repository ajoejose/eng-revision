---
title: "Classes and RAII"
tier: core
crash: 72h
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Classes and RAII

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** special member functions, RAII, rule of 0/3/5, inheritance, virtual dispatch

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- **RAII**: acquire a resource in a constructor, release it in the destructor. Destructors run on every exit path, including exceptions, so cleanup can't be forgotten.
- Six special members: default ctor, destructor, copy ctor, copy assignment, move ctor, move assignment. The compiler may generate them.
- **Rule of 0**: hold resources only in RAII members (unique_ptr, vector) and declare none of the special members. **Rule of 5**: if you manage a resource by hand, define all five.
- Give a polymorphic base class a **virtual destructor**, or deleting a derived object through a base pointer is undefined behaviour.
- Virtual calls dispatch through a vtable at runtime; inside constructors and destructors they dispatch to the class currently being built or destroyed.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *What is RAII and why is it exception-safe?* — Resource lifetime is tied to an object's lifetime. When an exception unwinds the stack, destructors of fully constructed objects run, so resources are released without explicit cleanup code.
2. *Explain the rule of 0, 3 and 5.* — Rule of 0: let members manage resources and declare no special members. Rule of 3 (pre-C++11): if you need a destructor, copy ctor or copy assignment, you need all three. Rule of 5: add move ctor and move assignment.
3. *Why does a base class need a virtual destructor?* — Deleting a derived object through a base pointer calls only the base destructor otherwise, which is undefined behaviour and usually leaks the derived part.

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
- Q:: When does the compiler NOT generate a move constructor? ;; A:: When the class has a user-declared copy constructor, copy assignment, move assignment or destructor.
- Q:: What is object slicing? ;; A:: Copying a derived object into a base object by value keeps only the base part; the derived data and dynamic type are lost.
- Q:: In what order are members destroyed? ;; A:: In reverse order of construction: the destructor body runs, then members in reverse declaration order, then base classes in reverse order.
- Q:: What happens when a constructor calls a virtual function? ;; A:: It dispatches to the version in the class being constructed, not to an override in a more-derived class.
- Q:: Name three standard RAII types. ;; A:: std::unique_ptr, std::lock_guard / std::scoped_lock, std::vector (also std::fstream, std::jthread).
- Q:: What does `= delete` on the copy constructor express? ;; A:: The type is non-copyable; any attempt to copy it fails to compile (e.g. unique_ptr, mutex).

## You can now…
- [ ] TODO

## References
TODO
