//! ---
//! title: "Smart pointers and ownership"
//! tier: core
//! crash: 72h
//! roles: [all]
//! status: draft         # stub → p0 → draft → reviewed
//! recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
//! last_tested: null
//! last_verified: null   # for industry facts
//! ---

//@ hide
// This file is the page AND the lab: tools/literate.py turns the //! lines into
// 05-smart-pointers-and-ownership.md, and CMake (labs/cpp) builds and runs it as a test.
//   g++ -std=c++23 -O2 -pthread 06-cpp/05-smart-pointers-and-ownership.cpp -latomic && ./a.out
#include <atomic>
#include <cstdio>
#include <cstdlib>
#include <memory>
#include <new>
#include <string>
#include <thread>
#include <utility>
#include <vector>

#include "../labs/cpp/lab.hpp"

// ---- count heap allocations --------------------------------------------------
static std::atomic<int> g_news{0}, g_deletes{0};   // atomic: threads allocate too
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wmismatched-new-delete"
void* operator new(std::size_t n) {
  ++g_news;
  if (void* p = std::malloc(n ? n : 1)) return p;
  throw std::bad_alloc();
}
void operator delete(void* p) noexcept { if (p) { ++g_deletes; std::free(p); } }
void operator delete(void* p, std::size_t) noexcept { operator delete(p); }
#pragma GCC diagnostic pop

struct Widget {
  static inline int alive = 0;
  int v;
  explicit Widget(int x = 0) : v(x) { ++alive; }
  ~Widget() { --alive; }
};

// ---- a fake C API handle -----------------------------------------------------
struct c_handle { int fd; };
int c_closed = 0;
c_handle* c_open(int fd) { return new c_handle{fd}; }
void c_close(c_handle* h) { ++c_closed; delete h; }
//@ show

//!
//! # Smart pointers and ownership
//!
//! > **Prereqs:** [classes and RAII](03-classes-and-raii.md), [value categories and move](04-value-categories-and-move.md) · **Home of:** ownership vocabulary, `unique_ptr`, `shared_ptr` and its control block, `make_shared`, `weak_ptr`, `enable_shared_from_this`, the aliasing constructor, how to pass smart pointers · **Used by:** [object model](06-object-model-and-abi.md), [concurrency library](11-concurrency-library.md), [idioms](15-idioms.md)
//!
//! ## ⚡ 2-minute version
//! <!-- p0:start -->
//! **TL;DR**
//! - Every heap object needs exactly one clear answer to "who deletes this?". **`unique_ptr`** = one owner, move-only, zero overhead. **`shared_ptr`** = shared ownership via an atomic reference count. **`weak_ptr`** = observes a shared object without keeping it alive. Raw pointers and references = non-owning borrows.
//! - `shared_ptr` is two pointers: one to the object, one to a **control block** holding the strong count, weak count and deleter. Copying it does an **atomic increment**; moving it doesn't.
//! - **`make_shared`** puts the object and the control block in **one allocation** (vs two for `shared_ptr<T>(new T)`). Downside: the memory isn't freed until the last `weak_ptr` is gone too.
//! - Two `shared_ptr`s that point to each other **leak** (the counts never reach zero). Break cycles with `weak_ptr` for back-edges and parent pointers.
//! - Never create a second `shared_ptr` from a raw pointer that's already owned (`shared_ptr<T>(this)` makes a second control block → double delete). Inherit `enable_shared_from_this` and call `shared_from_this()`.
//!
//! **Must-know numbers**
//! - `sizeof(unique_ptr<T>)` = 8 bytes (with a stateless deleter); `sizeof(shared_ptr<T>)` = 16 bytes on 64-bit.
//! - An uncontended atomic increment costs a few nanoseconds; when many cores copy the same `shared_ptr`, the control block's cache line bounces between them and it can cost 100× that.
//!
//! <details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>
//!
//! 1. *unique_ptr or shared_ptr?* — Default to `unique_ptr`: ownership is clear, it's free, and it converts to `shared_ptr` later if needed. Use `shared_ptr` only when lifetime is genuinely shared and not known statically (an object used by several async operations, a cache entry, a context that many children depend on).
//! 2. *Why prefer make_shared?* — One allocation instead of two (faster, better locality), and no repetition of the type. Use `shared_ptr(new T)` instead when you need a custom deleter, when `T` has a non-public constructor, or when the object is large and `weak_ptr`s may outlive it (make_shared keeps the whole block allocated until the weak count reaches zero).
//! 3. *Is shared_ptr thread-safe?* — The reference counts are: different threads can copy and destroy their own `shared_ptr` copies of the same object safely. The pointed-to object is not protected, and one `shared_ptr` *instance* can't be read and written from two threads at once (use `std::atomic<std::shared_ptr<T>>`, C++20).
//!
//! </details>
//! <!-- p0:end -->
//!
//! ---
//!
//! ## Why it exists
//!
//! `new` and `delete` by hand fail in three ways: forgetting to delete (leak), deleting twice (double free, heap corruption), and using after delete (use-after-free). All three come from **ownership** being implicit: nothing in `Widget* make_widget();` tells the caller whether to delete the result. Smart pointers are RAII types that encode ownership in the type system, so the compiler enforces it: you can't copy a `unique_ptr`, so you can't accidentally have two owners. Modern C++ code should have almost no `new`/`delete` outside of low-level containers and allocators.
//!
//! ## Mental model
//!
//! An ownership graph. Owners (solid arrows) keep objects alive; observers (dashed) don't.
//!
//! ```
//!  unique_ptr<A> ──owns──► A                        exactly one owner, moves transfer it
//!
//!  shared_ptr<B> ─┐       ┌──────────────────────┐
//!  shared_ptr<B> ─┼──────►│ control block        │
//!  weak_ptr<B> - -┘       │ strong = 2  weak = 1 │──► B   (object, or inside the block with make_shared)
//!                         │ deleter, allocator   │
//!                         └──────────────────────┘
//!  B is destroyed when strong → 0; the control block is freed when strong → 0 and weak → 0.
//!
//!  T* / T& / span<T> / string_view ─ - borrows - ─► any object   (must not outlive the owner)
//! ```
//!
//! **Where the analogy breaks:** ownership isn't always a tree. Shared ownership creates graphs, and graphs can have cycles, which reference counting can't collect. Languages with a tracing garbage collector can; C++ (like Swift and Rust's `Rc`) needs you to mark back-edges as weak.
//!
//! ## Core concepts
//!
//! ### 1. The ownership vocabulary
//!
//! | Type in an interface | Means |
//! |---|---|
//! | `T` (by value) | the callee/holder owns its own copy |
//! | `std::unique_ptr<T>` | sole owner; moving it transfers ownership |
//! | `std::shared_ptr<T>` | one of several owners |
//! | `std::weak_ptr<T>` | observer of a shared object; may find it gone |
//! | `T*` | non-owning, may be null |
//! | `T&` | non-owning, never null |
//! | `std::span<T>`, `std::string_view` | non-owning view of a sequence |
//!
//! Raw pointers are fine; **owning** raw pointers aren't. The C++ Core Guidelines' rule: a `T*` never owns.
//!
//! ### 2. `std::unique_ptr`
//!

bool unique_ptr_basics(std::size_t n) {
  auto w = std::make_unique<Widget>(42);   // C++14
  auto w2 = std::move(w);                  // ownership moves; w is now null
  Widget* raw = w2.get();                  // borrow without giving up ownership
  bool borrowed_ok = raw->v == 42;
  w2.reset(new Widget(1));                 // delete the old one, own the new one (raw now dangles)
  Widget* mine = w2.release();             // give up ownership: you must delete it
  delete mine;
  auto arr = std::make_unique<float[]>(n); // array form: uses delete[], value-initialised
  return !w && borrowed_ok && arr[n - 1] == 0.0f;
}

//!
//! - **Zero overhead.** With the default deleter (or any stateless deleter, like a captureless lambda) it's one pointer: empty-base optimisation stores the deleter in no space. A function-pointer deleter doubles it to 16 bytes. The generated code for `get()`, `*` and the destructor is the same as for a raw pointer.
//! - **Move-only.** The copy constructor is deleted, so two owners can't exist by accident. Return it by value from factories; pass it by value to sinks.
//! - **Custom deleters** make it the standard RAII wrapper for C handles:
//!

// a C API whose handles are opened and closed with plain functions (c_open/c_close)
using HandlePtr = std::unique_ptr<c_handle, decltype(&c_close)>;     // function pointer: 16 bytes
inline constexpr auto close_handle = [](c_handle* h) { c_close(h); };  // stateless lambda
using SlimHandlePtr = std::unique_ptr<c_handle, decltype(close_handle)>;   // 8 bytes (EBO)
static_assert(sizeof(HandlePtr) == 2 * sizeof(void*) && sizeof(SlimHandlePtr) == sizeof(void*));
// HandlePtr h(c_open(3), &c_close);   SlimHandlePtr s(c_open(4));   // closed automatically

//!
//! - **Incomplete types.** `unique_ptr<Impl>` can be a member when `Impl` is only forward-declared (the pimpl idiom), but the destructor of the owning class must be *defined* in the .cpp where `Impl` is complete: write `~Widget();` in the header and `Widget::~Widget() = default;` in the .cpp. Otherwise you get "invalid application of sizeof to incomplete type" ([idioms](15-idioms.md)).
//! - `make_unique<T>()` value-initialises (zeroes an `int[]`); C++20's `make_unique_for_overwrite` skips that for buffers you'll fill anyway.
//!
//! ### 3. `std::shared_ptr` and the control block
//!
//! ```
//!  shared_ptr<T> (16 bytes)            control block
//!  ┌───────────┬────────────┐          ┌──────────────────────────┐
//!  │ T* ptr    │ ctrl* cb   │─────────►│ vtable (for the deleter) │
//!  └─────┬─────┴────────────┘          │ atomic strong count      │
//!        │                             │ atomic weak count        │
//!        └────────────► T object       │ deleter, allocator       │
//!                                      │ [T object if make_shared]│
//!                                      └──────────────────────────┘
//! ```
//!
//! - **Copy** = atomic increment of the strong count. **Destroy** = atomic decrement; the thread that takes it to zero runs the deleter (destroys the object), then decrements the weak count and frees the block when that reaches zero too.
//! - **Move** = copy two pointers and null the source: no atomics. Move `shared_ptr`s when you can.
//! - **Thread safety:** the counts are atomic, so independent copies in different threads are safe. The object itself isn't synchronised, and a single `shared_ptr` variable written by one thread while another reads it is a data race. For that, use `std::atomic<std::shared_ptr<T>>` (C++20).
//! - **Cost:** 16-byte handle, a control block allocation, and atomic RMW operations on every copy. Uncontended, an atomic increment is a few nanoseconds; when many threads copy the same pointer (say, a global config read on every request), they fight over the control block's cache line ([false sharing and coherence](../02-computer-architecture/07-coherence-and-consistency.md)) and throughput collapses. Pass by `const&` or borrow a raw pointer in hot paths.
//! - The deleter is **captured at creation and type-erased**. `std::shared_ptr<Base> p = std::make_shared<Derived>();` calls `~Derived` even if `~Base` isn't virtual (the lab shows it). `unique_ptr<Base>` would not.
//!
//! ### 4. `make_shared` vs `shared_ptr<T>(new T)`
//!
//! | | `make_shared<T>(args)` | `shared_ptr<T>(new T(args))` |
//! |---|---|---|
//! | Allocations | **1** (object inside the control block) | 2 |
//! | Locality | count and object on nearby cache lines | separate |
//! | Custom deleter | no | yes |
//! | Non-public constructor | no (make_shared can't call it) | yes (inside a factory) |
//! | Memory freed when | strong **and** weak counts reach 0 | object at strong = 0, block at weak = 0 |
//!
//! The lab counts allocations (2 vs 1) and shows the last row: after `make_shared` + a surviving `weak_ptr`, the destructor has run but `operator delete` hasn't. For a 100 MB tensor observed by a long-lived `weak_ptr` cache, that's 100 MB that never comes back. `std::allocate_shared` is the allocator-aware version.
//!
//! ### 5. `std::weak_ptr` and cycles
//!

int observe(const std::weak_ptr<Widget>& w) {
  if (auto locked = w.lock()) {      // atomically: strong > 0 ? shared_ptr : empty
    return locked->v;                // safe: locked keeps it alive for this scope
  }
  return -1;                         // already destroyed
}

//!
//! Always use `lock()`; checking `!w.expired()` and then locking is a race (it can expire between the two calls).
//!
//! Uses: caches (hold entries weakly so they vanish when unused), observer lists, and **breaking cycles**:
//!

struct Node {
  static inline int alive = 0;
  std::shared_ptr<Node> next;  // owning
  std::weak_ptr<Node> prev;    // non-owning back edge breaks the cycle
  Node() { ++alive; }
  ~Node() { --alive; }
};

//!
//! If `prev` were a `shared_ptr`, two adjacent nodes would each hold the other's strong count at 1 forever: a leak that no destructor ever reports. LeakSanitizer does catch it (the lab's `BadNode` pair), which is a good reason to run tests under ASan. Typical cycles: parent ↔ child, object ↔ callback that captures a `shared_ptr` to the object, graph nodes.
//!
//! ### 6. `enable_shared_from_this`
//!
//! An object that needs to hand out `shared_ptr`s to itself (registering itself in a list, capturing itself in an async callback) must not write `std::shared_ptr<T>(this)`: that creates a second, independent control block and the object is deleted twice.
//!

struct Session : std::enable_shared_from_this<Session> {
  std::vector<std::shared_ptr<Session>>* registry;
  explicit Session(std::vector<std::shared_ptr<Session>>* r) : registry(r) {}
  void start() {
    registry->push_back(shared_from_this());   // shares the existing control block
    // in async code: io.async_read([self = shared_from_this()] { self->on_read(); });
  }
};

//!
//! `enable_shared_from_this` stores a `weak_ptr` to the object, filled in when the first `shared_ptr` takes ownership. Consequences: `shared_from_this()` only works if the object is already owned by a `shared_ptr` (otherwise it throws `std::bad_weak_ptr` since C++17), and never from the constructor (not owned yet). Make the constructor private and offer a `static create()` factory to enforce it.
//!
//! ### 7. The aliasing constructor
//!

struct Model { std::vector<float> weights = std::vector<float>(8, 1.0f); };
std::shared_ptr<std::vector<float>> weights_of(const std::shared_ptr<Model>& model) {
  return std::shared_ptr<std::vector<float>>(model, &model->weights);   // shares model's count
}

//!
//! `weights` points at a member but shares `model`'s control block: as long as `weights` lives, the whole `Model` stays alive. Use it to hand out pointers to parts of an object (a layer's weights, a sub-buffer of a big allocation) without exposing the owner.
//!
//! ### 8. Passing smart pointers
//!
//! | Parameter | Use when the function… |
//! |---|---|
//! | `Widget&` / `const Widget&` / `Widget*` | just uses the object (the common case; works with any owner) |
//! | `std::unique_ptr<Widget>` by value | takes ownership (sink); caller writes `f(std::move(p))` |
//! | `std::unique_ptr<Widget>&` | may reseat the caller's pointer (rare) |
//! | `std::shared_ptr<Widget>` by value | keeps a copy (stores it); caller can `std::move` to avoid the increment |
//! | `const std::shared_ptr<Widget>&` | might keep a copy, not always |
//! | `std::weak_ptr<Widget>` | wants to observe without extending lifetime |
//!
//! The anti-pattern: `void draw(std::shared_ptr<Widget> w)` for a function that just uses `w`. It costs two atomics per call and forces every caller to have a `shared_ptr`.
//!
//! Conversions: `unique_ptr` → `shared_ptr` is implicit from an rvalue (`std::shared_ptr<T> s = std::move(u);`); the reverse is impossible. Casts: `std::static_pointer_cast`, `std::dynamic_pointer_cast` (share the control block).
//!
//! ### 9. Implementing them (the interview version)
//!

template <class T, class D = std::default_delete<T>>
class MiniUnique {
 public:
  MiniUnique() = default;
  explicit MiniUnique(T* p, D d = D{}) noexcept : p_(p), d_(std::move(d)) {}
  ~MiniUnique() { reset(); }
  MiniUnique(const MiniUnique&) = delete;
  MiniUnique& operator=(const MiniUnique&) = delete;
  MiniUnique(MiniUnique&& o) noexcept : p_(std::exchange(o.p_, nullptr)), d_(std::move(o.d_)) {}
  MiniUnique& operator=(MiniUnique&& o) noexcept {
    if (this != &o) { reset(o.release()); d_ = std::move(o.d_); }
    return *this;
  }
  T* release() noexcept { return std::exchange(p_, nullptr); }
  void reset(T* p = nullptr) noexcept { if (T* old = std::exchange(p_, p)) d_(old); }
  T* get() const noexcept { return p_; }
  T& operator*() const { return *p_; }
  T* operator->() const noexcept { return p_; }
  explicit operator bool() const noexcept { return p_ != nullptr; }
 private:
  T* p_ = nullptr;
  [[no_unique_address]] D d_;
};

template <class T>
class MiniShared {
  struct Block {
    std::atomic<long> strong{1};
    T* obj;
    explicit Block(T* o) : obj(o) {}
  };
 public:
  MiniShared() = default;
  explicit MiniShared(T* p) : b_(p ? new Block(p) : nullptr) {}
  MiniShared(const MiniShared& o) noexcept : b_(o.b_) {
    if (b_) b_->strong.fetch_add(1, std::memory_order_relaxed);  // a new owner needs no ordering
  }
  MiniShared(MiniShared&& o) noexcept : b_(std::exchange(o.b_, nullptr)) {}
  MiniShared& operator=(MiniShared o) noexcept { std::swap(b_, o.b_); return *this; }  // copy-and-swap
  ~MiniShared() {
    // release: our last use happens-before the delete; acquire: the deleter sees everyone's.
    // (Boost writes release + an acquire fence; acq_rel is equivalent here and TSan-friendly.)
    if (b_ && b_->strong.fetch_sub(1, std::memory_order_acq_rel) == 1) {
      delete b_->obj;
      delete b_;
    }
  }
  long use_count() const noexcept { return b_ ? b_->strong.load(std::memory_order_relaxed) : 0; }
  T* get() const noexcept { return b_ ? b_->obj : nullptr; }
  T& operator*() const { return *b_->obj; }
 private:
  Block* b_ = nullptr;
};

//!
//! What interviewers look for: copy deleted and moves `noexcept` in `MiniUnique`; `reset` swaps in the new pointer *before* deleting the old one; `MiniShared` increments with `relaxed` (a new owner already has a reference, so nothing needs publishing) and decrements with `acq_rel` (or `release` plus an `acquire` fence, as Boost does; libstdc++ uses `acq_rel`) so that every other thread's last use of the object happens-before the delete ([memory model](10-memory-model-and-atomics.md)); self-assignment handled (copy-and-swap); and a clear list of what's missing compared with the real thing: weak counts, type-erased deleters, `make_shared`'s combined allocation, aliasing, arrays and converting constructors. The lab tests both, including four threads copying one `MiniShared` 4,000 times under TSan.
//!
//! ### Running example: ownership in an accelerator runtime
//!
//! ```cpp
//! class Device;                                           // shared by everything opened on it
//! class Context { std::shared_ptr<Device> dev_; ... };    // keeps the device alive
//! class Buffer  { std::shared_ptr<Context> ctx_; DeviceMem mem_; ... };   // move-only, owns its memory
//! class Run     { std::shared_ptr<Context> ctx_; std::vector<Buffer*> args_; ... };  // borrows buffers
//! ```
//!
//! Children hold `shared_ptr`s to their parents, so destruction order is correct no matter what order the user drops things: the device closes only after the last context, and a context only after its last buffer. Buffers are uniquely owned by the user (moved into whatever needs them). A run *borrows* buffers by pointer: the API documents that buffers must outlive the run, or the run takes `shared_ptr<Buffer>` if that can't be guaranteed (asynchronous completion). There are no parent → child `shared_ptr`s, so there are no cycles.
//!
//! ### 🔬 P2: Under the hood
//!
//! **libstdc++'s control block.** `_Sp_counted_base` holds `_M_use_count` and `_M_weak_count`; the weak count is "number of weak_ptrs + (use_count > 0 ? 1 : 0)", so the last strong owner's decrement of the weak count is what frees the block when no weak pointers exist. If the program isn't linked with pthreads, libstdc++ uses non-atomic increments (`__gthread_active_p()`), which is why single-threaded benchmarks under-report the cost.
//!
//! **`std::atomic<std::shared_ptr<T>>` (C++20).** Replaces the deprecated `std::atomic_load(&sp)` free functions. Mainstream implementations aren't lock-free (they use a spin lock bit packed into the pointer), so check `is_lock_free()`. It's the standard way to publish a read-mostly configuration that readers can grab with one atomic load (the lab does this).
//!
//! **Intrusive reference counting.** Putting the count inside the object (`boost::intrusive_ptr`, `llvm::IntrusiveRefCntPtr`, COM's `AddRef`/`Release`) makes the handle 8 bytes, avoids the separate block, and lets you recover a counted pointer from a raw `this`. The cost is that the type must be designed for it.
//!
//! **Deferred reclamation.** Reference counting forces readers to write (the increment). For read-mostly concurrent data, **hazard pointers** and **RCU** let readers access shared objects without touching a shared count; both were adopted for C++26 (`std::hazard_pointer`, `std::rcu_domain`). The Linux kernel uses RCU heavily.
//!
//! **`std::out_ptr` / `std::inout_ptr` (C++23).** Adapt a smart pointer to C APIs that return a handle through a `T**` out-parameter: `c_open(&std::out_ptr(handle))` resets `handle` with the result.
//!
//! ## In my work
//!
//! - **XRT-style APIs** model the device, hardware context, kernel and buffer objects as value types holding `shared_ptr`s to implementation objects, so copying a handle is cheap and a buffer keeps its context alive. Knowing that tells you why dropping the last handle to a context in the wrong thread can trigger a heavyweight teardown there.
//! - **MLIR/LLVM** use `std::unique_ptr` for ownership of passes, modules (`OwningOpRef<ModuleOp>`) and contexts, and non-owning pointers/handles (`Operation*`, `Value`) everywhere else: the IR owns its operations, and passes borrow them. Reference counting is rare and intrusive when it appears.
//! - **Async completion** (a callback when a DMA or kernel run finishes) is the classic place for `enable_shared_from_this`: the callback captures `shared_from_this()` so the object can't be destroyed while the device is still writing into its buffers.
//!
//! Prompts:
//! - In a runtime with asynchronous runs, what must keep a buffer alive until the device is done with it? What happens if the user drops their last reference early?
//! - Where would a `shared_ptr` cycle hide in an event/callback system, and how would you detect it in CI?
//!
//! ## Across the industry
//!
//! | | C++ | Rust | Swift / Obj-C | Python | Java / Go |
//! |---|---|---|---|---|---|
//! | Unique owner | `unique_ptr` | `Box<T>` (and every value) | — | — | — |
//! | Shared owner | `shared_ptr` (atomic counts) | `Rc<T>` (non-atomic), `Arc<T>` (atomic) | ARC (compiler-inserted retain/release) | refcount + cycle collector | tracing GC |
//! | Weak | `weak_ptr` | `Weak<T>` | `weak` / `unowned` | `weakref` | `WeakReference` |
//! | Cycles | leak unless weak | leak unless `Weak` | leak unless weak | collected | collected |
//!
//! Rust's split between `Rc` and `Arc` makes the atomic cost opt-in, and the compiler stops you sending an `Rc` across threads. In C++, every `shared_ptr` pays for atomics.
//!
//! ## Gotchas
//!
//! - `std::shared_ptr<T>(this)` or two `shared_ptr`s built from the same raw pointer: two control blocks, double delete.
//! - Calling `shared_from_this()` in the constructor, or on an object not owned by a `shared_ptr`.
//! - Cycles of `shared_ptr` (parent ↔ child, object ↔ its own callback).
//! - Passing `shared_ptr` by value to functions that only use the object.
//! - `make_shared` for a huge object with long-lived `weak_ptr`s: the memory stays allocated.
//! - `unique_ptr<T>` with `T` incomplete and the owner's destructor defined in the header.
//! - `std::unique_ptr<int> p(new int[10]);` — uses `delete`, not `delete[]`: UB. Use `unique_ptr<int[]>` or `vector`.
//! - `if (!w.expired()) w.lock()->use();` races; use the result of `lock()`.
//! - `auto p = sp.get(); sp.reset(); *p;` — use-after-free.
//!

//@ hide
struct BadNode {
  static inline int alive = 0;
  std::shared_ptr<BadNode> other;
  BadNode() { ++alive; }
  ~BadNode() { --alive; }
};

// ---- polymorphic deletion without a virtual destructor -----------------------
struct NoVirtualBase { ~NoVirtualBase() {} };
struct DerivedOwner : NoVirtualBase {
  static inline int destroyed = 0;
  ~DerivedOwner() { ++destroyed; }
};

int main() {
  lab::section("unique_ptr basics");
  CHECK(unique_ptr_basics(16));

  lab::section("unique_ptr is free");
  auto lambda_del = [](c_handle* h) { c_close(h); };
  CHECK(sizeof(std::unique_ptr<int>) == sizeof(int*));
  CHECK(sizeof(std::unique_ptr<c_handle, decltype(lambda_del)>) == sizeof(void*));  // empty deleter: EBO
  CHECK(sizeof(std::unique_ptr<c_handle, void (*)(c_handle*)>) == 2 * sizeof(void*));
  {
    HandlePtr h(c_open(3), &c_close);
    CHECK(h->fd == 3);
  }
  CHECK(c_closed == 1);
  {
    std::unique_ptr<c_handle, decltype(lambda_del)> h(c_open(4));
    auto moved = std::move(h);
    CHECK(!h && moved);
  }
  CHECK(c_closed == 2);
  auto arr = std::make_unique<float[]>(16);  // delete[] is used, value-initialised
  CHECK(arr[15] == 0.0f);
  auto raw = std::make_unique<Widget>(1).release();  // you own it now
  delete raw;
  CHECK(Widget::alive == 0);

  lab::section("make_shared: one allocation instead of two");
  int before = g_news;
  { auto sp = std::shared_ptr<Widget>(new Widget(1)); }
  int two_step = g_news - before;
  before = g_news;
  { auto sp = std::make_shared<Widget>(1); }
  int one_step = g_news - before;
  std::printf("  shared_ptr(new T): %d allocations, make_shared: %d\n", two_step, one_step);
  CHECK(two_step == 2 && one_step == 1);

  lab::section("reference counts");
  auto a = std::make_shared<Widget>(7);
  {
    auto b = a;                      // copy: count 2 (atomic increment)
    CHECK(a.use_count() == 2);
    auto c = std::move(b);           // move: no count change
    CHECK(a.use_count() == 2 && !b);
  }
  CHECK(a.use_count() == 1);

  lab::section("weak_ptr: observe without owning");
  std::weak_ptr<Widget> w = a;
  CHECK(w.use_count() == 1);
  CHECK(observe(w) == 7);
  a.reset();
  CHECK(Widget::alive == 0 && w.expired() && observe(w) == -1);

  lab::section("make_shared + weak_ptr keeps the memory, not the object");
  int del_before = g_deletes;
  auto big = std::make_shared<Widget>(9);
  std::weak_ptr<Widget> watcher = big;
  big.reset();
  CHECK(Widget::alive == 0);              // destructor ran at strong count 0
  CHECK(g_deletes == del_before);         // but the combined block is still allocated
  watcher.reset();
  CHECK(g_deletes == del_before + 1);     // freed at weak count 0

  lab::section("cycles leak; weak back-edges fix them");
  std::weak_ptr<BadNode> leaked;
  {
    auto x = std::make_shared<BadNode>(), y = std::make_shared<BadNode>();
    x->other = y; y->other = x;
    leaked = x;
  }
  CHECK(BadNode::alive == 2);  // leaked: each keeps the other alive (LeakSanitizer would report it)
  if (auto x = leaked.lock()) x->other.reset();  // break the cycle by hand
  CHECK(BadNode::alive == 0);
  {
    auto x = std::make_shared<Node>(), y = std::make_shared<Node>();
    x->next = y; y->prev = x;
  }
  CHECK(Node::alive == 0);

  lab::section("enable_shared_from_this");
  std::vector<std::shared_ptr<Session>> registry;
  {
    auto s = std::make_shared<Session>(&registry);
    s->start();
    CHECK(s.use_count() == 2);  // shares the same control block
  }
  CHECK(registry.size() == 1 && registry[0].use_count() == 1);
  Session stack_session(&registry);
  try { stack_session.start(); CHECK(false); } catch (const std::bad_weak_ptr&) { CHECK(true); }

  lab::section("aliasing constructor");
  std::shared_ptr<std::vector<float>> wview;
  { auto model = std::make_shared<Model>(); wview = weights_of(model); }
  CHECK(wview->size() == 8 && wview.use_count() == 1);  // model is still alive through wview

  lab::section("shared_ptr remembers the right deleter");
  { std::shared_ptr<NoVirtualBase> p = std::make_shared<DerivedOwner>(); }
  CHECK(DerivedOwner::destroyed == 1);  // deleter captured at creation: ~DerivedOwner runs
  { std::unique_ptr<int> u = std::make_unique<int>(5); std::shared_ptr<int> s = std::move(u); CHECK(*s == 5 && !u); }

  lab::section("std::atomic<std::shared_ptr> (C++20)");
  std::atomic<std::shared_ptr<int>> cfg{std::make_shared<int>(1)};
  std::thread writer([&] { for (int i = 2; i <= 1000; ++i) cfg.store(std::make_shared<int>(i)); });
  int last = 0; bool monotonic = true;
  for (int i = 0; i < 1000; ++i) { int v = *cfg.load(); monotonic &= v >= last; last = v; }
  writer.join();
  CHECK(monotonic && *cfg.load() == 1000);

  lab::section("MiniUnique and MiniShared");
  {
    MiniUnique<Widget> u(new Widget(3));
    MiniUnique<Widget> u2 = std::move(u);
    CHECK(!u && u2->v == 3 && sizeof(u2) == sizeof(void*));
    u2.reset(new Widget(4));
    CHECK(Widget::alive == 1 && (*u2).v == 4);
    MiniShared<Widget> s1(new Widget(5));
    {
      MiniShared<Widget> s2 = s1;
      MiniShared<Widget> s3;
      s3 = s2;
      CHECK(s1.use_count() == 3);
    }
    CHECK(s1.use_count() == 1 && Widget::alive == 2);
    std::vector<std::thread> ts;
    for (int t = 0; t < 4; ++t)
      ts.emplace_back([s1] { for (int i = 0; i < 1000; ++i) { MiniShared<Widget> c = s1; (void)c; } });
    for (auto& t : ts) t.join();
    CHECK(s1.use_count() == 1);
  }
  CHECK(Widget::alive == 0);

  return lab::finish();
}
//@ show

//! ## Lab
//!
//! **This page is the lab.** It's generated from [`05-smart-pointers-and-ownership.cpp`](05-smart-pointers-and-ownership.cpp), and every code block above except the runtime sketch is compiled from that file. Its hidden `main()` replaces global `operator new`/`delete` to count allocations, then checks `unique_ptr` sizes with three kinds of deleter, compares `make_shared` with `shared_ptr(new T)`, shows the object destroyed but the block still allocated while a `weak_ptr` lives, leaks a cycle (and fixes it), exercises `enable_shared_from_this` and `bad_weak_ptr`, the aliasing constructor, type-erased deleters and `atomic<shared_ptr>`, and tests `MiniUnique`/`MiniShared` from four threads (TSan-clean).
//!
//! Predict before running:
//! 1. How many allocations does `std::shared_ptr<int> s = std::make_unique<int>(5);` do in total?
//! 2. Remove the manual `x->other.reset()` and build with `-DLAB_SANITIZE=address`. What does the test report?
//! 3. `std::vector<std::shared_ptr<Widget>> v(1000, std::make_shared<Widget>());` — how many `Widget`s and how many control blocks?
//!
//! ## Recall
//! - Q:: sizeof(unique_ptr<T>) with the default deleter, and with a function-pointer deleter? ;; A:: One pointer (8 bytes on 64-bit); 16 bytes with a function pointer (stateless deleters take no space via EBO).
//! - Q:: What's in a shared_ptr's control block? ;; A:: Atomic strong and weak counts, the deleter and allocator (type-erased), and with make_shared the object itself.
//! - Q:: Cost of copying vs moving a shared_ptr? ;; A:: Copy: atomic increment of the strong count (and a decrement later). Move: two pointer copies, no atomics.
//! - Q:: Two advantages and two drawbacks of make_shared? ;; A:: One allocation and better locality (plus exception safety and no repeated type). Can't use a custom deleter or private constructor, and memory is held until the last weak_ptr dies.
//! - Q:: Is shared_ptr thread-safe? ;; A:: The counts are atomic, so separate copies in different threads are safe; the object isn't synchronised, and one shared_ptr instance can't be read and written concurrently (use atomic<shared_ptr>).
//! - Q:: Why can shared_ptr<Base> delete a Derived correctly without a virtual destructor? ;; A:: The deleter is captured at creation (for Derived) and type-erased in the control block.
//! - Q:: What's wrong with `std::shared_ptr<T>(this)` inside a member function? ;; A:: It creates a second control block for an object already owned elsewhere, causing a double delete. Use enable_shared_from_this.
//! - Q:: When does shared_from_this() throw bad_weak_ptr? ;; A:: When the object isn't owned by any shared_ptr (e.g. on the stack, or called from the constructor).
//! - Q:: How do you break a shared_ptr cycle? ;; A:: Make the back-edge (child → parent, callback → owner) a weak_ptr.
//! - Q:: Why use w.lock() rather than checking w.expired() first? ;; A:: The object can expire between the check and the use; lock() atomically returns an owning pointer or empty.
//! - Q:: What does the aliasing constructor `shared_ptr<U>(owner, ptr)` do? ;; A:: Points at ptr (usually a member) while sharing owner's control block, keeping the whole owner alive.
//! - Q:: How should a function that only reads a Widget take it? ;; A:: const Widget& (or Widget* if nullable), not a smart pointer: it works with any owner and costs nothing.
//! - Q:: Which memory orders does a hand-written shared_ptr need for increment and decrement? ;; A:: Increment: relaxed (the new owner already holds a reference). Decrement: acq_rel (or release + acquire fence before delete) so all other uses happen-before the delete.
//! - Q:: Requirement for unique_ptr<Impl> with Impl incomplete in the header? ;; A:: Declare the owner's destructor in the header and define it in the .cpp where Impl is complete.
//!
//! ## You can now…
//! - [ ] Choose between value, unique_ptr, shared_ptr, weak_ptr and raw pointer/reference for any ownership situation
//! - [ ] Wrap a C handle in unique_ptr with a custom deleter and explain the size cost
//! - [ ] Draw a shared_ptr and its control block and explain what copy, move and destroy do
//! - [ ] Explain make_shared's trade-offs and the weak_ptr memory-retention effect
//! - [ ] Find and break shared_ptr cycles, and use enable_shared_from_this correctly
//! - [ ] Pass smart pointers to functions the right way
//! - [ ] Implement a minimal unique_ptr and an atomically counted shared_ptr
//!
//! ## References
//! - S. Meyers, *Effective Modern C++*, chapter 4 (items 18–22)
//! - H. Sutter, GotW #91 "Smart Pointer Parameters"; C++ Core Guidelines R.20–R.37
//! - cppreference.com: std::unique_ptr, std::shared_ptr, std::weak_ptr, std::enable_shared_from_this
