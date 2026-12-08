---
title: "The C language"
tier: brief
crash: 4w
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# The C language

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** types, pointers, arrays, structs, memory layout, storage duration, preprocessor

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- C exposes memory directly: **pointers** hold addresses, `*p` reads the pointee, `&x` takes an address, and pointer arithmetic moves in units of the pointed-to type.
- Arrays **decay** to a pointer to their first element when passed to functions, so size information is lost.
- **Structs** lay members out in order with **padding** for alignment; `sizeof` includes padding.
- Storage duration: **automatic** (stack, ends at scope exit), **static** (whole program), **allocated** (`malloc`/`free`, you manage it).
- The **preprocessor** runs first: `#include` pastes files, `#define` substitutes text, `#if` selects code.

**Must-know numbers and formulas**
- sizeof(char) = 1 by definition; pointers are 8 bytes on 64-bit systems.
- struct {char c; int i;} is usually 8 bytes: 3 bytes of padding after c.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *What does `p + 1` mean for `int *p`?* — The address sizeof(int) bytes further on: the next int, not the next byte.
2. *Why does sizeof(arr) differ inside a function?* — Inside the function the parameter is a pointer, so sizeof gives the pointer size, not the array size.
3. *Why is struct padding added?* — So each member sits at an address aligned to its type's requirement, which the hardware needs for efficient (or legal) access.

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
- Q:: What is a dangling pointer? ;; A:: A pointer to memory that has been freed or gone out of scope.
- Q:: Stack vs heap allocation in C? ;; A:: Stack: automatic, freed at scope exit, fast. Heap: malloc/free, lives until freed.
- Q:: How do you reduce struct padding? ;; A:: Order members from largest to smallest alignment (or pack explicitly, at a performance cost).
- Q:: What does `const int *p` vs `int *const p` mean? ;; A:: Pointer to const int (can't change the value) vs const pointer to int (can't change the address).
- Q:: What does the preprocessor do? ;; A:: Text substitution before compilation: includes, macros and conditional compilation.
- Q:: What is undefined about reading an uninitialised local? ;; A:: Its value is indeterminate; reading it is undefined behaviour in most cases.

## You can now…
- [ ] TODO

## References
TODO
