---
title: "Python question bank"
tier: brief
crash: 4w
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Python question bank

> **Prereqs:** [Python for engineers](../08-build-and-codebases/07-python-for-engineers.md) · **Home of:** Python interview question bank · **Used by:** [coding rounds](01-coding-rounds.md)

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
Coding rounds are increasingly in Python, and ML compiler roles add questions on NumPy/PyTorch semantics and Python tooling (MLIR Python bindings, IRON, Triton are all Python front ends). Fluent, idiomatic Python reads as competence.

## Mental model
Answer with the data model in mind: everything is an object; names are references; mutability decides whether a change is visible elsewhere.

## Core concepts
**Language**
- Mutable vs immutable; default-argument trap (`def f(x=[])` shares one list); `is` vs `==`.
- Iterators and generators (`yield`, `yield from`, generator expressions); `itertools` (`chain`, `groupby`, `islice`, `product`).
- Decorators (with `functools.wraps`; decorator with arguments = function returning a decorator); `functools.lru_cache`, `cache`.
- Context managers (`__enter__/__exit__`, `contextlib.contextmanager`).
- Closures and late binding (`[lambda: i for i in range(3)]` all return 2; fix with `lambda i=i: i`).
- Data model: `__repr__`, `__eq__`/`__hash__`, `__len__`, `__iter__`, `__getitem__`; `dataclasses`, `typing`.
- GIL: one thread runs Python bytecode at a time; threads help I/O, processes or native code (NumPy, PyTorch release the GIL) help CPU work. Free-threaded builds (PEP 703) exist from 3.13.

**Complexity of built-ins**: list append/pop() O(1), insert(0)/pop(0) O(n), `x in list` O(n); dict/set O(1) average; `deque` O(1) both ends; `heapq` push/pop O(log n); `bisect` O(log n) search (insert O(n)); `sorted` O(n log n), stable.

**NumPy / PyTorch**
- Broadcasting rules (align trailing dims; size 1 stretches).
- Views vs copies: slicing gives views; fancy indexing copies; `reshape` may copy, `view` never does (errors if impossible); `.contiguous()`.
- dtypes and promotion; device placement; `torch.no_grad()`, `requires_grad`, `.detach()`.
- Vectorise loops: replace per-element Python with array ops.
- Custom op: `torch.autograd.Function` (forward/backward) or `torch.library.custom_op` with a fake/meta kernel for torch.compile.

**Live-coding favourites**: LRU cache (`OrderedDict.move_to_end` or dict + doubly linked list), decorator with retry/timing, generator pipeline over a large file, top-k with `heapq`, interval merge, tokenize/parse small expressions, matrix multiply in NumPy vs loops.

## In my work
mlir-aie's IRON API, MLIR Python bindings and Triton kernels are all Python; questions like "how would you write a decorator that registers a kernel and caches its compiled binary by shape?" connect Python fluency directly to compiler tooling.

## Across the industry
| Role | Python emphasis |
|---|---|
| ML compiler / framework | PyTorch internals, torch.compile, custom ops, bindings |
| Kernel engineer | Triton, NumPy references, benchmarking scripts |
| Generalist SWE | idioms, data structures, complexity |

## Gotchas
- Mutating a list while iterating over it.
- Catching bare `except:` hides KeyboardInterrupt and bugs.
- Integer division `//` floors toward −∞ (−7 // 2 = −4), unlike C++.

## Recall
- Q:: Complexity of list.insert(0, x)? ;; A:: O(n).
- Q:: Module for a heap? ;; A:: heapq.
- Q:: What does functools.wraps do? ;; A:: Copies the wrapped function's name and docstring to the wrapper.
- Q:: What is a closure? ;; A:: A function capturing variables from its enclosing scope.
- Q:: What does yield do? ;; A:: Makes a function a generator that produces values lazily.

## You can now…
- [ ] Write decorators, generators and context managers from memory
- [ ] State the complexity of Python built-ins
- [ ] Explain broadcasting and views vs copies in NumPy/PyTorch

## References
- Python documentation: Data model, functools, itertools, collections
- Luciano Ramalho, *Fluent Python* (2nd ed.)
- NumPy documentation: broadcasting; PyTorch documentation: custom operators
