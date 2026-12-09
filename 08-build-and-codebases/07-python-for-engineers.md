---
title: "Python for engineers"
tier: core
crash: 1w
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Python for engineers

> **Prereqs:** none beyond programming basics · **Home of:** Python for systems and ML engineers · **Used by:** [Triton](../12-parallel-programming/05-triton.md), [PyTorch 2](../14-mlir-ml-compilers/10-pytorch2-compile.md), [Python question bank](../18-interview/03-python-question-bank.md)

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

Most ML tooling is driven from Python: PyTorch, JAX, Triton, IRON for AIE, test scripts and reference implementations. Many ML compiler roles run coding rounds in Python or expect fluent PyTorch. Knowing Python's data model and performance characteristics lets you write correct references, fast tooling and good bindings.

## Mental model

Python is a convenient control room: you give high-level instructions, and the heavy machinery (NumPy, PyTorch, compiled extensions) does the work in C/C++/CUDA. Speed comes from keeping heavy work inside the machinery, not looping over elements in the control room.

```python
import numpy as np
a = np.random.rand(1024, 1024).astype(np.float32)
b = np.random.rand(1024, 1024).astype(np.float32)
c = a @ b                      # one call into BLAS: fast
# vs. three nested Python loops: ~a billion interpreted operations, hours
```

**Where the analogy breaks:** crossing between Python and native code has overhead per call, so many tiny calls are slow too.

## Core concepts

### 1. The data model
Everything is an object; names are references; mutability matters (lists vs tuples); dunder methods (`__len__`, `__getitem__`, `__iter__`, `__eq__`, `__hash__`) define behaviour; `dataclasses` for simple records.

### 2. Iteration, generators, decorators, context managers
Generators (`yield`) produce values lazily; comprehensions are idiomatic; decorators wrap functions (`functools.wraps`); context managers (`with`) guarantee cleanup (files, locks, timers).

### 3. The GIL and concurrency
CPython's global interpreter lock lets one thread run bytecode at a time: threads help I/O-bound work; CPU-bound work needs processes, native code that releases the GIL, or free-threaded builds (emerging).

### 4. NumPy and PyTorch semantics
Vectorised operations, broadcasting, dtypes, views vs copies (slicing returns views; fancy indexing copies), memory layout (`.strides`, `.contiguous()`), device placement for tensors.

### 5. Bindings
**pybind11** (or nanobind) exposes C++ functions and classes to Python with automatic type conversion and NumPy buffer support; used by many compiler and runtime projects.

### Running example: a NumPy reference for kernel validation
```python
def ref_gemm(a, b, c=None):
    out = a.astype(np.float32) @ b.astype(np.float32)   # FP32 reference
    return out if c is None else out + c

def check(got, a, b, rtol=1e-2, atol=1e-2):
    want = ref_gemm(a, b)
    err = np.abs(got - want)
    assert np.all(err <= atol + rtol * np.abs(want)), f"max err {err.max()}"
```

### 🔬 P2: Python internals
Reference counting and the cycle collector, descriptors and properties, `__slots__`, the buffer protocol, asyncio, and profiling with cProfile and py-spy.

## In my work

Prompts:
- How does IRON use Python to generate MLIR, and what runs in Python vs compiled code?
- Write a NumPy reference and tolerance check for an int8 GEMM with requantisation.

## Across the industry

| Use | Tools |
|---|---|
| Kernel DSLs | Triton, Pallas, IRON, CuTe DSL |
| References and tests | NumPy, PyTorch, pytest |
| Bindings | pybind11, nanobind, Cython |

## Gotchas

- **Mutable default arguments.**
- **Python loops over array elements.**
- **Views vs copies** surprises when mutating slices.
- **Comparing floats with ==** in tests.

## Recall
- Q:: What does a decorator do? ;; A:: Wraps a function to add behaviour, returning a new callable.
- Q:: Mutable default argument pitfall? ;; A:: The default is created once and shared across calls.
- Q:: How do you make an object usable in a with block? ;; A:: Implement __enter__ and __exit__ (or use contextlib.contextmanager).
- Q:: Library to bind C++ to Python? ;; A:: pybind11 (or nanobind).
- Q:: How do you speed up CPU-bound Python? ;; A:: Vectorise with NumPy, use multiprocessing, or move hot code to C++/Numba.

## You can now…
- [ ] Explain Python's data model, generators, decorators and context managers.
- [ ] Explain the GIL and when threads help.
- [ ] Use NumPy/PyTorch vectorisation, broadcasting and views correctly.
- [ ] Write a reference implementation and tolerance check for a kernel.

## References
- L. Ramalho, *Fluent Python* (2nd ed.).
- NumPy documentation: broadcasting, indexing, copies and views.
- pybind11 documentation.
