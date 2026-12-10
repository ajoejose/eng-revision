---
title: "Coroutines and modules"
tier: brief
crash: none
roles: [all]
status: draft         # stub → p0 → draft → reviewed
recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
last_tested: null
last_verified: null   # for industry facts
---

# Coroutines and modules

> **Prereqs:** [lambdas](07-lambdas.md), [concurrency library](11-concurrency-library.md), [compiling and linking](../01-foundations/04-compile-and-link.md) · **Home of:** C++20 coroutine mechanics (frames, promise types, awaiters, symmetric transfer), generators and tasks, coroutine lifetime pitfalls; C++20 modules vs headers, `import std` · **Used by:** async runtime design, [build systems](../08-build-and-codebases/01-cmake.md)

## ⚡ 2-minute version
<!-- p0:start -->
**TL;DR**
- A **coroutine** is a function that can suspend and resume. Any function using `co_await`, `co_yield` or `co_return` is one. Its locals live in a **heap-allocated frame** (which the compiler may elide), not on the stack, so it can return to its caller and continue later.
- C++20 provides the language machinery, not ready-made types: the return type's **`promise_type`** controls creation, suspension points, results and exceptions; an **awaiter** (`await_ready`, `await_suspend`, `await_resume`) controls what `co_await x` does. C++23 adds `std::generator`; C++26's `std::execution` integrates with coroutines.
- C++ coroutines are **stackless**: only the coroutine's own frame is saved, so you can only suspend in the coroutine body itself, not in a function it calls. Frames are small, and switching costs about as much as a function call.
- Main pitfall: **lifetimes**. Reference parameters, `string_view`s and lambda captures can dangle after the first suspension, because the caller's stack frame (or the lambda object) may be gone.
- **Modules** (C++20) replace textual `#include` with compiled interfaces: `export module tiles;` / `import tiles;`. Macros don't leak, each interface is parsed once, and `import std;` (C++23) imports the whole standard library faster than one big header. Build-system and compiler support became usable around 2024–2025 (CMake 3.28+ with Ninja).

<details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>

1. *What happens when a coroutine is called?* — The compiler allocates a frame (parameters copied or moved in, the promise object, locals, the current suspension point), constructs the promise, calls `get_return_object()` to make the value returned to the caller, then `co_await promise.initial_suspend()`. The body then runs until a suspension point, at which control returns to whoever called or resumed it.
2. *What does `co_await x` do?* — Gets an awaiter from x, calls `await_ready()`; if false, suspends the coroutine and calls `await_suspend(handle)`, which can schedule the handle to be resumed later, return another handle to resume immediately (symmetric transfer), or return false to not suspend. When resumed, `await_resume()`'s result becomes the value of the expression.
3. *Why does a coroutine taking `const std::string&` often crash?* — The reference is copied into the frame, but it refers to the caller's object; if the caller passed a temporary or returns before the coroutine resumes, the reference dangles. Take parameters by value in coroutines that suspend.

</details>
<!-- p0:end -->

---

## Why it exists

Asynchronous code (waiting for I/O, a DMA transfer, a kernel completion) traditionally means callbacks or state machines: the logic is split across functions and the state lives in hand-written structs. Coroutines let you write the same logic as straight-line code with `co_await`, and the compiler builds the state machine. Generators (`co_yield`) express lazy sequences without iterator boilerplate.

Headers are a 1970s text-inclusion mechanism: every TU re-parses `<vector>` and every transitive include, macros leak between unrelated code, and include order can change meaning. Modules make interfaces a compiled artifact with explicit exports, which can cut build times sharply for template-heavy code.

## Mental model

```
 caller                      coroutine frame (heap, or elided)
 ──────                      ┌───────────────────────────────────┐
 auto t = run_layer(loop); ─►│ promise (result, continuation)    │
 t.start() ───resume────────►│ params (copied!), locals          │
         ◄──suspended────────│ resume point = "after co_await #1"│
 loop.run() ─resume─────────►│ ... continues from the saved point│
                             └───────────────────────────────────┘
 co_await expr:  await_ready()? ── yes ──► continue
                       │ no
                 suspend; await_suspend(h) → schedule h / return another handle / false
                 ...later: h.resume() → await_resume() is the value of the expression
```

## Core concepts

### 1. The pieces

| Piece | Role |
|---|---|
| **coroutine** | any function whose body uses `co_await`, `co_yield` or `co_return` |
| **return type** (`Generator<T>`, `Task<T>`) | what the caller gets; must have a nested `promise_type` (or a `coroutine_traits` specialisation) |
| **promise_type** | lives in the frame: `get_return_object`, `initial_suspend`, `final_suspend`, `return_value`/`return_void`, `yield_value`, `unhandled_exception`, optional `operator new` and `await_transform` |
| **coroutine_handle<P>** | a non-owning pointer to the frame: `resume()`, `destroy()`, `done()`, `promise()` |
| **awaiter** | the object `co_await` works with: `await_ready`, `await_suspend`, `await_resume` |

`co_yield v` is `co_await promise.yield_value(v)`. `co_return v` calls `promise.return_value(v)` and then `co_await promise.final_suspend()`.

### 2. A generator

```cpp
template <class T> class Generator {
 public:
  struct promise_type {
    T current;
    Generator get_return_object() { return Generator{handle::from_promise(*this)}; }
    std::suspend_always initial_suspend() noexcept { return {}; }   // lazy
    std::suspend_always final_suspend() noexcept { return {}; }     // keep frame so done() works
    std::suspend_always yield_value(T v) { current = std::move(v); return {}; }
    void return_void() {}
    void unhandled_exception() { throw; }
  };
  std::optional<T> next() { h_.resume(); return h_.done() ? std::nullopt : std::optional(h_.promise().current); }
  ~Generator() { if (h_) h_.destroy(); }       // the owner destroys the frame
  ...
};

Generator<int> tile_offsets(int rows, int cols, int tile) {
  for (int r = 0; r < rows; r += tile)
    for (int c = 0; c < cols; c += tile) co_yield r * cols + c;
}
```

The loop variables survive between `next()` calls because they live in the frame. C++23's `std::generator<T>` is the standard version (with range support: `for (int off : tile_offsets(...))`), available in GCC 14+ and recent MSVC.

### 3. Tasks, awaiters and symmetric transfer

A `Task<T>` is a lazy coroutine that another coroutine can `co_await`. When the child finishes, its `final_suspend` resumes whoever awaited it. Returning a handle from `await_suspend` (**symmetric transfer**) jumps directly to that coroutine without growing the stack, so long chains of tasks don't overflow it.

```cpp
struct FinalAwaiter {
  bool await_ready() noexcept { return false; }
  std::coroutine_handle<> await_suspend(std::coroutine_handle<promise_type> h) noexcept {
    return h.promise().continuation;      // resume the parent (or noop_coroutine())
  }
  void await_resume() noexcept {}
};

struct DmaAwaiter {                       // what a driver API would return
  EventLoop& loop; int bytes;
  bool await_ready() const noexcept { return bytes == 0; }
  void await_suspend(std::coroutine_handle<> h) { loop.ready.push_back(h); }  // resume on completion
  int await_resume() const noexcept { return bytes; }
};

Task<int> load_tile(EventLoop& loop, int id) { co_return co_await dma(loop, 4096); }
Task<int> run_layer(EventLoop& loop) {
  int a = co_await load_tile(loop, 0);    // reads like blocking code...
  int b = co_await load_tile(loop, 1);    // ...but each co_await returns to the event loop
  co_return a + b;
}
```

The lab runs this: `run_layer` starts, suspends at the first DMA, and the event loop resumes it each time a "DMA" completes. Exceptions thrown in a child are stored by `unhandled_exception` and rethrown from `await_resume` in the parent, so `try`/`catch` works across `co_await`.

### 4. Frames and allocation

The frame holds the promise, copies of the parameters, locals that live across suspension points and the resume index. It's allocated with `operator new` (the promise can provide its own, e.g. from an arena) unless the compiler proves the coroutine's lifetime is nested in the caller's and the frame size is known: **heap allocation elision** (HALO). The lab counts allocations: GCC 13 allocates one frame for the generator; Clang 18 elides it. Don't rely on elision in hot paths; give the promise a custom allocator if allocation matters.

### 5. Lifetimes: the main source of bugs

- **Reference parameters** are copied into the frame *as references*. `Task<void> f(const std::string& s)` called as `f("temp")` dangles after the first suspension. Take parameters by value.
- **Lambda coroutines:** captures live in the lambda object, not the frame. `[&x]() -> Task<void> { co_await ...; use(x); }` breaks if the lambda (a temporary) is destroyed while the coroutine is suspended. Pass state as parameters instead of captures.
- **`this`** in member coroutines: the object must outlive the coroutine (use `shared_from_this()`).
- **Who destroys the frame:** exactly one owner (the `Task`/`Generator` object) must call `destroy()`; a frame that's never resumed to completion and never destroyed leaks.
- **Resuming on another thread:** the coroutine continues on whatever thread resumes it, so code after `co_await` can be on a different thread from code before it. Thread-local state and locks held across `co_await` are bugs.

### 6. Modules

```cpp
// tiles.cppm — module interface unit
module;
#include <cstddef>                 // global module fragment: legacy headers
export module tiles;
import std;                        // C++23: the whole standard library as a module
export namespace tiles {
  constexpr std::size_t kTile = 64;
  std::size_t count(std::size_t n) { return (n + kTile - 1) / kTile; }
}
namespace tiles::detail { int helper(); }   // not exported: invisible to importers

// main.cpp
import tiles;
int main() { return static_cast<int>(tiles::count(1000)); }
```

| | Headers | Modules |
|---|---|---|
| Mechanism | textual inclusion, re-parsed per TU | compiled once into a binary module interface (BMI) |
| Macros | leak in and out | don't leak out of a module (header units are the exception) |
| Visibility | everything declared is visible | only what's `export`ed |
| Order dependence | include order can change meaning | import order doesn't matter |
| Build | any order, embarrassingly parallel | dependency order: interfaces before importers (the build system must scan sources) |
| ODR | violations easy, undiagnosed | many become diagnosable |

Practical status: `import std;` works in MSVC, Clang 18+ with libc++ and GCC 15; CMake 3.28+ with the Ninja generator handles module dependency scanning (`FILE_SET CXX_MODULES`). Large codebases (LLVM, Chromium) still use headers; adoption is gradual, often starting with `import std;` and new leaf libraries *(verify current toolchain versions before relying on this)*.

### 🔬 P2: Details for deep rounds

**Stackless vs stackful.** Stackful coroutines/fibers (Boost.Context, `ucontext`, Go goroutines) give each coroutine its own stack, so any nested call can suspend, at the cost of reserving stack memory per coroutine and a heavier context switch. C++20 chose stackless for minimal memory (frames are sized exactly) and so the compiler can optimise across suspension points, accepting "function colouring" (only coroutines can `co_await`).

**`await_suspend` return types.** `void`: always suspend. `bool`: `false` means "don't suspend after all" (the result is already available). `coroutine_handle<>`: suspend and resume that handle immediately (symmetric transfer; return `std::noop_coroutine()` to return to the resumer).

**`await_transform`.** A promise can intercept every `co_await` in its coroutine, e.g. to forbid awaiting certain types, to attach a cancellation token, or to record scheduling information.

**Coroutines and `std::execution`.** C++26 senders are awaitable inside coroutines with a suitable promise (`std::execution::task` is proposed for C++26 *(verify)*), and coroutines can be adapted to senders, so structured concurrency and coroutine syntax combine.

**Modules and templates.** Templates exported from a module are stored in the BMI in a parsed form and instantiated in importers, so template-heavy code gets the largest build-time wins. BMIs aren't portable between compilers or even compiler flags, so libraries still ship sources (or headers) and each build compiles the interfaces.

## In my work

Coroutines suit asynchronous device APIs: submit a DMA, `co_await` its completion, submit the kernel, `co_await` that, read back, with an event loop or completion thread resuming coroutines from interrupts or a completion ring. The code reads like the synchronous version but keeps many transfers in flight on one thread. In host-side runtimes and serving code (pipelining weight uploads with compute), this replaces nested callbacks. The lifetime rules matter even more here: a coroutine suspended on a device operation must keep its buffers alive until the device is done, which usually means owning them in the frame (by-value parameters or `shared_ptr`). Modules interest compiler projects mostly as a build-time win for heavy template code (LLVM/MLIR headers are expensive to parse), though LLVM itself hasn't adopted them.

Prompt: design an `awaitable` for "kernel run completed" in a runtime that signals completion through a polling thread. Who resumes the coroutine, and on which thread does the code after `co_await` run?

## Across the industry

| Language | Model |
|---|---|
| C++20 | stackless; library-defined types via promise/awaiter |
| Rust | stackless `async`/`await`; futures polled by an executor (Tokio) |
| Python | `async def` + `asyncio` event loop; generators with `yield` |
| C# / JavaScript | `async`/`await` on Tasks/Promises |
| Go | stackful goroutines scheduled by the runtime |
| Kotlin | stackless `suspend` functions |

## Gotchas

- Reference or `string_view` parameters dangling after the first `co_await`.
- Capturing lambdas as coroutines (captures die with the lambda object).
- Forgetting `destroy()`: leaked frames. Destroying a frame twice: crash.
- `final_suspend` that doesn't suspend (`suspend_never`) and then calling `done()`/`destroy()` on the freed frame.
- Holding a mutex across `co_await` (resumption may be on another thread).
- Deep chains of tasks without symmetric transfer overflow the stack.
- Modules: mixing `#include <vector>` and `import std;` in one TU can cause redefinition issues on some toolchains; BMIs aren't compatible across compilers or flags.

## Lab

[`labs/cpp/16_coroutines.cpp`](../labs/cpp/16_coroutines.cpp) implements `Generator<T>` (tile offsets, an infinite Fibonacci sequence), a `Task<T>` with symmetric transfer and exception propagation, and an event loop that resumes coroutines waiting on a fake DMA, counting frame allocations (1 with GCC 13, 0 with Clang 18 thanks to elision).

Try:
1. Change `load_tile` to take `const std::string& name` and call it with a temporary. Run under ASan.
2. Make `Task::promise_type::initial_suspend` return `suspend_never`. What changes in `trace` and why?
3. Replace symmetric transfer in `FinalAwaiter` with `h.promise().continuation.resume(); return std::noop_coroutine();` and chain 100,000 tasks. What happens to the stack?

## Recall
- Q:: What makes a function a coroutine? ;; A:: Using co_await, co_yield or co_return in its body.
- Q:: Where do a coroutine's locals live? ;; A:: In a coroutine frame, heap-allocated by default (elidable), not on the caller's stack.
- Q:: What does promise_type control? ;; A:: Creating the return object, initial and final suspension, storing results (return_value/yield_value), handling exceptions, and optionally allocation and await_transform.
- Q:: Name the three awaiter functions and their roles. ;; A:: await_ready (skip suspension?), await_suspend (what to do with the suspended handle), await_resume (the result of co_await).
- Q:: What is symmetric transfer? ;; A:: Returning a coroutine_handle from await_suspend so control jumps directly to that coroutine without growing the stack.
- Q:: Stackless vs stackful coroutines? ;; A:: Stackless (C++20): only the coroutine's own frame is saved; it can suspend only in its own body. Stackful: a full stack per coroutine; any nested call can suspend.
- Q:: Why are reference parameters dangerous in coroutines? ;; A:: The frame stores the reference, not the object; after a suspension the referenced caller object may be gone.
- Q:: What is HALO? ;; A:: Heap allocation elision for coroutine frames when the compiler proves the coroutine's lifetime is nested in the caller's.
- Q:: Three advantages of modules over headers? ;; A:: Interfaces compiled once (faster builds), macros don't leak, only exported names are visible (and import order doesn't matter).
- Q:: What does `import std;` give you? ;; A:: (C++23) The whole standard library as one module, typically faster to import than including a few headers.

## You can now…
- [ ] Explain what the compiler does when a coroutine is called, suspends and resumes
- [ ] Write a generator and a task type with promise_type and awaiters
- [ ] Explain symmetric transfer and frame allocation/elision
- [ ] Avoid coroutine lifetime bugs with parameters, captures and threads
- [ ] Write a module interface and explain how modules differ from headers

## References
- L. Baker, "Asymmetric Transfer" blog series on C++ coroutines
- cppreference: Coroutines (C++20), Modules (C++20), std::generator
- G. Nishanov, P0057 (Coroutines TS); CMake documentation: cxxmodules
