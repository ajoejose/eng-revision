---
title: "Python for engineers"
tier: core
crash: 1w
roles: [all]
status: p0            # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Python for engineers

> **Prereqs:** TODO · **Home of:** TODO · **Covers:** data model, generators, decorators, context managers, the GIL, NumPy and PyTorch tensor semantics, pybind11

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- Python's **data model**: everything is an object; dunder methods (`__len__`, `__getitem__`) define behaviour; names are references.
- **Generators** (`yield`) produce values lazily; **decorators** wrap functions; **context managers** (`with`) handle setup and cleanup.
- The **GIL** lets only one thread run Python bytecode at a time: threads help I/O-bound work; use processes or native code for CPU-bound work (free-threaded builds are arriving).
- NumPy/PyTorch: vectorised operations, broadcasting, views vs copies, dtype and device; avoid Python loops over elements.
- **pybind11** (or nanobind) exposes C++ functions and classes to Python.

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *What is the GIL and when does it matter?* — A lock allowing one thread to execute Python bytecode at a time. It limits CPU-bound multithreading; native code like NumPy releases it, and I/O-bound threads are fine.
2. *Generator vs list?* — A generator yields values lazily with O(1) memory; a list materialises everything.
3. *View vs copy in NumPy?* — Slicing returns a view sharing memory (writes affect the original); fancy indexing and some ops return copies.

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
- Q:: What does a decorator do? ;; A:: Wraps a function to add behaviour, returning a new callable.
- Q:: Mutable default argument pitfall? ;; A:: The default is created once and shared across calls.
- Q:: How do you make an object usable in a with block? ;; A:: Implement __enter__ and __exit__ (or use contextlib.contextmanager).
- Q:: Library to bind C++ to Python? ;; A:: pybind11 (or nanobind).
- Q:: How do you speed up CPU-bound Python? ;; A:: Vectorise with NumPy, use multiprocessing, or move hot code to C++/Numba.

## You can now…
- [ ] TODO

## References
TODO
