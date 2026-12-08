---
title: "Object model and ABI"
tier: core
crash: 1w
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Object model and ABI

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** object layout, vtables, alignment and padding, EBO, name mangling, Itanium ABI

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- An object's **layout**: members in declaration order with padding for alignment; `sizeof` is a multiple of the alignment.
- A class with virtual functions holds a hidden **vptr** to its class's **vtable** (array of function pointers); a virtual call loads the vptr, then the slot, then calls indirectly.
- **Empty base optimisation (EBO)** gives empty base classes zero size; C++20 `[[no_unique_address]]` does the same for members.
- The **ABI** fixes layout, calling convention, name mangling and exception handling so separately compiled code works together; Linux uses the **Itanium C++ ABI**.
- Changing a class's layout or virtual functions breaks ABI for code compiled against the old version.

**Must-know numbers and formulas**
- Typical sizes on x86-64: pointer 8, vptr 8; struct {char; double;} = 16.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *What does a virtual call cost?* — Two dependent loads (vptr, vtable slot) and an indirect call that blocks inlining; usually a few ns, more when mispredicted or cold.
2. *What breaks ABI compatibility?* — Changing member layout or order, adding or reordering virtual functions, changing inline function or template behaviour, or changing the standard library's ABI (e.g. libstdc++ dual ABI).
3. *What is EBO?* — An empty base class takes no space in the derived object, which policy-based and allocator-aware types rely on.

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
- Q:: Where is the vptr stored? ;; A:: Usually at the start of the object.
- Q:: What is name mangling? ;; A:: Encoding a function's namespace, class and parameter types into its symbol name.
- Q:: What does [[no_unique_address]] allow? ;; A:: An empty member to take no storage.
- Q:: Which ABI does Linux use for C++? ;; A:: The Itanium C++ ABI.
- Q:: Why may multiple inheritance adjust 'this'? ;; A:: Each base subobject sits at a different offset, so converting pointers adds an offset (thunks in vtables).

## You can now…
- [ ] TODO

## References
TODO
