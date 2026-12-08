---
title: "Python question bank"
tier: brief
crash: 4w
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Python question bank

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** questions linked to 08/07

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Python rounds test fluency: data model, iterators/generators, decorators, context managers, closures, mutability and the GIL.
- ML roles add NumPy/PyTorch: broadcasting, views vs copies, dtypes and devices, autograd basics, writing a custom op.
- Common prompts: implement an LRU cache, a decorator with arguments, a generator pipeline, vectorise a loop.
- Know complexity of built-ins: list append O(1), insert at front O(n), dict/set O(1) average.
- Write clean, idiomatic code: comprehensions, `collections` (deque, Counter, defaultdict), `heapq`, `bisect`.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *Write a decorator that times a function.* — Define `timed(f)` returning a wrapper decorated with `@functools.wraps(f)` that records `time.perf_counter()` before and after calling `f(*args, **kwargs)`, prints the difference and returns the result.
2. *Why is `[[0]*n]*m` a bug?* — It repeats the same inner list m times, so changing one row changes all; use `[[0] * n for _ in range(m)]`.
3. *How do you speed up a Python loop over a big array?* — Vectorise with NumPy or PyTorch operations, or move it to compiled code (Numba, C++ extension).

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
- Q:: Complexity of list.insert(0, x)? ;; A:: O(n).
- Q:: Module for a heap? ;; A:: heapq.
- Q:: What does functools.wraps do? ;; A:: Copies the wrapped function's name and docstring to the wrapper.
- Q:: What is a closure? ;; A:: A function capturing variables from its enclosing scope.
- Q:: What does yield do? ;; A:: Makes a function a generator that produces values lazily.

## You can now…
- [ ] TODO

## References
TODO
