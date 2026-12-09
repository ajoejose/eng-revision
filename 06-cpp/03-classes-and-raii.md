---
title: "Classes and RAII"
tier: core
crash: 72h
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Classes and RAII

> **Prereqs:** [language core](01-language-core.md), [error handling](02-error-handling.md) · **Home of:** RAII, special member functions, rule of 0/3/5 · **Used by:** [value categories and move](04-value-categories-and-move.md), [object model](05-object-model-and-abi.md)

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

Resources (memory, files, locks, device buffers, DMA channels) must be released exactly once, on every path, including early returns and exceptions. Manual cleanup gets this wrong. RAII ties a resource's lifetime to an object's lifetime, so the compiler guarantees cleanup. It's the foundation of idiomatic C++ and the first thing C++ interviews probe.

## Mental model

A hotel key card that deactivates when you check out. You don't have to remember to return access; leaving (the object's destructor running at the end of its scope) does it automatically, whatever route you take out of the building.

```cpp
class DeviceBuffer {                       // RAII wrapper for an accelerator buffer
 public:
  explicit DeviceBuffer(size_t bytes) : ptr_(dev_alloc(bytes)), size_(bytes) {}
  ~DeviceBuffer() { if (ptr_) dev_free(ptr_); }          // release exactly once
  DeviceBuffer(const DeviceBuffer&) = delete;            // no accidental double free
  DeviceBuffer& operator=(const DeviceBuffer&) = delete;
  DeviceBuffer(DeviceBuffer&& o) noexcept : ptr_(std::exchange(o.ptr_, nullptr)), size_(o.size_) {}
  DeviceBuffer& operator=(DeviceBuffer&& o) noexcept {
    if (this != &o) { if (ptr_) dev_free(ptr_); ptr_ = std::exchange(o.ptr_, nullptr); size_ = o.size_; }
    return *this;
  }
 private:
  void* ptr_; size_t size_;
};
```

**Where the analogy breaks:** objects can be moved: ownership of the key card can pass to someone else, leaving the original holder with nothing to deactivate.

## Core concepts

### 1. Constructors, destructors and lifetime
Construction acquires and establishes invariants; the destructor releases. Destructors of fully constructed objects run in reverse order of construction when a scope ends, normally or by exception. Members are destroyed in reverse declaration order, then bases.

### 2. The special member functions
Default constructor, destructor, copy constructor, copy assignment, move constructor, move assignment. The compiler generates them under rules: declaring a destructor or copy operation suppresses the implicit move operations; declaring a move operation deletes the implicit copies.

### 3. Rule of 0, 3 and 5
- **Rule of 0 (preferred):** hold resources only through RAII members (`std::unique_ptr`, `std::vector`, your wrappers) and declare none of the special members.
- **Rule of 3 (pre-C++11):** if you define a destructor, copy constructor or copy assignment, you probably need all three.
- **Rule of 5:** add move constructor and move assignment, marked `noexcept`.

### 4. Inheritance and virtual functions
Virtual functions dispatch on the dynamic type via the vtable ([object model](05-object-model-and-abi.md)). Polymorphic bases need a **virtual destructor**; otherwise deleting a derived object through a base pointer is undefined behaviour. Mark overrides with `override`; prevent further overriding with `final`. Copying a derived object into a base object by value **slices** it.

### 5. Standard RAII types
`std::unique_ptr` (exclusive ownership), `std::shared_ptr` (shared, reference-counted), `std::lock_guard`/`std::scoped_lock` (mutexes), `std::vector`/`std::string` (memory), `std::fstream`, `std::jthread`.

### Running example
In the GEMM lab, packed A/B buffers and timing scopes are natural RAII objects: a `std::vector<float>` for packed panels (rule of 0) and a scope timer that prints elapsed time in its destructor. On an accelerator, the `DeviceBuffer` above wraps device allocation so a failed kernel launch can't leak memory.

### 🔬 P2: Details that come up in deep rounds
Exception safety in constructors (members already constructed are destroyed if a later one throws), function-try-blocks, `= default` vs user-provided (affects triviality and aggregate status), copy-and-swap idiom, and why `std::exchange` simplifies move operations.

## In my work

Prompts:
- Which runtime objects in an accelerator stack (buffer objects, kernels, contexts, command queues) should be RAII types, and which need shared ownership?
- How would you wrap an XRT-style buffer so it can't outlive its device context?

## Across the industry

| | C++ RAII | Rust | Go / Java | C |
|---|---|---|---|---|
| Cleanup | destructors, deterministic | Drop, deterministic, ownership enforced | GC + defer / try-with-resources | manual, goto cleanup |

## Gotchas

- **Missing virtual destructor** in a polymorphic base.
- **Defining a destructor and losing implicit moves** (copies happen silently).
- **Self-assignment** in hand-written assignment operators.
- **Throwing from destructors** (they're noexcept by default; throwing terminates).

## Recall
- Q:: When does the compiler NOT generate a move constructor? ;; A:: When the class has a user-declared copy constructor, copy assignment, move assignment or destructor.
- Q:: What is object slicing? ;; A:: Copying a derived object into a base object by value keeps only the base part; the derived data and dynamic type are lost.
- Q:: In what order are members destroyed? ;; A:: In reverse order of construction: the destructor body runs, then members in reverse declaration order, then base classes in reverse order.
- Q:: What happens when a constructor calls a virtual function? ;; A:: It dispatches to the version in the class being constructed, not to an override in a more-derived class.
- Q:: Name three standard RAII types. ;; A:: std::unique_ptr, std::lock_guard / std::scoped_lock, std::vector (also std::fstream, std::jthread).
- Q:: What does `= delete` on the copy constructor express? ;; A:: The type is non-copyable; any attempt to copy it fails to compile (e.g. unique_ptr, mutex).

## You can now…
- [ ] Write an RAII wrapper with correct copy/move semantics.
- [ ] Explain when the compiler generates each special member.
- [ ] Apply the rule of 0, 3 and 5.
- [ ] Explain virtual destructors, override/final and slicing.

## References
- B. Stroustrup, *A Tour of C++* (3rd ed.), resource management chapter.
- C++ Core Guidelines: C.20–C.22 (rule of zero/five), C.35 (virtual destructors).
- cppreference.com: rule of three/five/zero.
