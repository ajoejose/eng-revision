//! ---
//! title: "Idioms"
//! tier: brief
//! crash: 4w
//! roles: [all]
//! status: draft         # stub → p0 → draft → reviewed
//! recall_score: null    # % of Recall questions answered correctly last time (tools/quiz.py)
//! last_tested: null
//! last_verified: null   # for industry facts
//! ---

//@ hide
// This file is the page AND the lab: tools/literate.py turns the //! lines into
// 15-idioms.md, and CMake (labs/cpp) builds and runs it as a test.
//   g++ -std=c++23 -O2 -pthread 06-cpp/15-idioms.cpp -latomic && ./a.out
#include <cstdlib>
#include <cstring>
#include <memory>
#include <new>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

#include "../labs/cpp/lab.hpp"

static int g_news = 0;
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wmismatched-new-delete"
void* operator new(std::size_t n) { ++g_news; if (void* p = std::malloc(n ? n : 1)) return p; throw std::bad_alloc(); }
void operator delete(void* p) noexcept { std::free(p); }
void operator delete(void* p, std::size_t) noexcept { std::free(p); }
#pragma GCC diagnostic pop
//@ show

//!
//! # Idioms
//!
//! > **Prereqs:** [classes and RAII](03-classes-and-raii.md), [smart pointers](05-smart-pointers-and-ownership.md), [object model and ABI](06-object-model-and-abi.md), [templates](08-templates-and-generic-code.md) · **Home of:** pimpl, type erasure, small-buffer optimisation, policy-based design, strong types, scope guards, passkey, NVI, hidden friends, copy-on-write · **Used by:** [STL internals](12-stl-internals.md), library and runtime API design
//!
//! ## ⚡ 2-minute version
//! <!-- p0:start -->
//! **TL;DR**
//! - **Pimpl** ("pointer to implementation"): the public class holds only `std::unique_ptr<Impl>`, and `Impl` is defined in the .cpp. It gives a stable ABI and faster builds (users don't recompile when internals change) at the cost of a heap allocation and an indirection per call.
//! - **Type erasure**: one concrete type that can hold *any* type with a given interface, by value, without a common base class. Internally a `Concept` interface with virtual functions and a templated `Model<T>` that wraps the real object. `std::function`, `std::any`, `std::move_only_function` and `std::shared_ptr`'s deleter all work this way.
//! - **Small-buffer optimisation (SBO)**: store small objects inside the owner instead of on the heap (`std::string` SSO, `std::function`, `llvm::SmallVector`). Saves allocations and cache misses; costs object size and makes moves copy the bytes.
//! - **Policy-based design**: a class template takes behaviours as template parameters (`Tile<Storage, BoundsCheck>`): combinations are chosen at compile time with zero run-time cost.
//! - Smaller idioms: **strong types** (`Bytes` vs `Elements` can't be mixed), **scope guards** (run cleanup on exit, dismiss on success), **passkey** (a public constructor only one class can call), **NVI** (public non-virtual function calling a private virtual), **hidden friends** (operators found only by ADL).
//!
//! <details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>
//!
//! 1. *What does pimpl buy, and what are its pitfalls?* — ABI stability and compile-time firewalling: private members can change without changing the header or the object size. Pitfalls: one allocation per object, an indirection per call (blocks inlining), and the destructor (and move operations) must be declared in the header but defined in the .cpp where `Impl` is complete, or `unique_ptr<Impl>` won't compile.
//! 2. *How does std::function store a lambda it knows nothing about?* — Type erasure: a templated wrapper (model) implements an abstract call/copy/destroy interface (concept) for the specific lambda type, and `std::function` stores a pointer to it (or the model itself in its small buffer) plus the interface's function pointers. Calls go through one indirect call.
//! 3. *Virtual functions vs type erasure vs templates?* — Templates: compile-time, fastest, but every user is a template and types are fixed at compile time. Virtual functions: run-time polymorphism, but types must inherit from your base and are usually handled by pointer. Type erasure: run-time polymorphism with value semantics and no inheritance requirement (any type with the right members), at the cost of some boilerplate and an allocation for large types.
//!
//! </details>
//! <!-- p0:end -->
//!
//! ---
//!
//! ## Why it exists
//!
//! Idioms are reusable solutions to problems the language doesn't solve directly: hiding implementation details across a binary boundary, storing different types behind one interface without forcing them into a hierarchy, avoiding heap allocations for small objects, and making illegal states (mixing bytes and elements) unrepresentable. They show up constantly in library and runtime APIs, and interviewers use them to test whether you understand the trade-offs among compile-time and run-time polymorphism, ABI and performance.
//!
//! ## Mental model
//!
//! ```
//!  pimpl:          Runtime ──unique_ptr──► Impl (defined only in runtime.cpp)
//!                  header shows one pointer → layout never changes
//!
//!  type erasure:   AnyKernel ─┬─ [ small buffer: Model<Scale> ]       (fits: no heap)
//!                             └─ Concept* ──► heap: Model<Lut>         (too big: heap)
//!                  Concept: virtual run(), clone(), ~Concept()  ← implemented by Model<T> for each T
//!
//!  policies:       Tile<InlineStorage<16>, NoCheck>      Tile<HeapStorage, BoundsCheck>
//!                  ↑ different types, each fully inlined, chosen at compile time
//! ```
//!
//! ## Core concepts
//!
//! ### 1. Pimpl
//!

// --- runtime.h: what users see (no implementation types, stable layout) ---
class Runtime {
 public:
  explicit Runtime(int device);
  ~Runtime();                              // declared here, defined where Impl is complete
  Runtime(Runtime&&) noexcept;
  Runtime& operator=(Runtime&&) noexcept;
  int submit(int job);
  int device() const;
 private:
  struct Impl;                             // forward declaration only
  std::unique_ptr<Impl> impl_;
};
// --- runtime.cpp ---
struct Runtime::Impl {
  int device;
  std::vector<int> queue;                  // free to change without recompiling users
  int submitted = 0;
};
Runtime::Runtime(int device) : impl_(std::make_unique<Impl>(Impl{device, {}, 0})) {}
Runtime::~Runtime() = default;
Runtime::Runtime(Runtime&&) noexcept = default;
Runtime& Runtime::operator=(Runtime&&) noexcept = default;
int Runtime::submit(int job) { impl_->queue.push_back(job); return ++impl_->submitted; }
int Runtime::device() const { return impl_->device; }

//!
//! - **Why the out-of-line destructor:** `unique_ptr<Impl>`'s deleter needs `sizeof(Impl)`, so any function that might destroy `impl_` (destructor, move assignment) must be compiled where `Impl` is complete. Defaulting them in the header fails with "incomplete type".
//! - **Benefits:** `sizeof(Runtime)` is one pointer forever (adding members to `Impl` doesn't break the ABI, [object model](06-object-model-and-abi.md)); headers don't include heavy driver or third-party headers; changing internals recompiles one .cpp.
//! - **Costs:** a heap allocation per object, an extra pointer hop per call, no inlining of member functions across the boundary, and `const` member functions can still modify `*impl_` (a `propagate_const` wrapper fixes that).
//! - Copying needs a hand-written deep copy (`impl_(std::make_unique<Impl>(*o.impl_))`) if the class should be copyable.
//!
//! ### 2. Type erasure
//!
//! The goal: `std::vector<AnyKernel>` holding a `Scale`, a `Bias` and a `Lut` that share no base class, stored by value.
//!

namespace simple {   // the plain version; the small-buffer version is in section 3
class AnyKernel {
  struct Concept {                                       // the interface, internal
    virtual ~Concept() = default;
    virtual double run(double) const = 0;
    virtual std::unique_ptr<Concept> clone() const = 0;
  };
  template <class K> struct Model final : Concept {       // adapts any K with K::run
    K k;
    explicit Model(K x) : k(std::move(x)) {}
    double run(double x) const override { return k.run(x); }
    std::unique_ptr<Concept> clone() const override { return std::make_unique<Model>(*this); }
  };
  std::unique_ptr<Concept> self_;
 public:
  template <class K> AnyKernel(K k) : self_(std::make_unique<Model<K>>(std::move(k))) {}
  AnyKernel(const AnyKernel& o) : self_(o.self_->clone()) {}   // value semantics
  AnyKernel(AnyKernel&&) noexcept = default;
  double run(double x) const { return self_->run(x); }
};
}  // namespace simple

// three kernels with no common base class
struct Scale { double a; double run(double x) const { return a * x; } };
struct Bias { double b; double run(double x) const { return x + b; } };
struct Lut { double table[16]; double run(double x) const { return table[static_cast<int>(x) & 15]; } };  // 128 B

//!
//! - The **constructor template** is where the concrete type is still known; after that, only the `Concept` interface is.
//! - Users need no base class and no `virtual` in their types; any type with `run(double) const` works (a concept can check it at the constructor).
//! - The version in section 3 adds a 32-byte **small buffer**: `Scale` and `Bias` are constructed in place (no allocation), while the 128-byte `Lut` goes to the heap, and copies preserve that.
//! - The same structure is behind `std::function` (call + copy + destroy), `std::any` (copy + destroy + type_info), `std::shared_ptr` (deleter), `std::move_only_function`, `std::format`'s argument store and `llvm::unique_function`. Hand-rolled vtables (a static struct of function pointers instead of virtual functions) are a common optimisation.
//!
//! ### 3. Small-buffer optimisation
//!
//! Store objects up to some size inside the owning object; spill to the heap otherwise.
//!
//! | Type | Inline capacity (libstdc++) |
//! |---|---|
//! | `std::string` | 15 chars |
//! | `std::function` | 16 bytes (trivially copyable, suitably aligned callables) |
//! | `std::any` | 8 bytes (nothrow-movable types) |
//! | `llvm::SmallVector<T, N>` | N elements (you choose) |
//! | `absl::InlinedVector<T, N>` | N elements |
//!
//! Trade-offs: the owner gets bigger (a `SmallVector<T, 16>` member costs 16 × sizeof(T) even when empty), moving an inline object means moving or copying its bytes (so `noexcept` and stable addresses need care), and alignment of the buffer must cover the stored type. Choose N from measurement: the size that covers, say, 95% of real cases.
//!
//! The full small-buffer version of `AnyKernel`: models up to 32 bytes are built inside the object with placement new, bigger ones go to the heap, and copies preserve where each lives.

class AnyKernel {
  struct Concept {
    virtual ~Concept() = default;
    virtual double run(double) const = 0;
    virtual Concept* clone_into(void* buf) const = 0;   // placement copy into a buffer
    virtual Concept* clone_heap() const = 0;
  };
  template <class K> struct Model final : Concept {
    K k;
    explicit Model(K x) : k(std::move(x)) {}
    double run(double x) const override { return k.run(x); }
    Concept* clone_into(void* buf) const override { return ::new (buf) Model(*this); }
    Concept* clone_heap() const override { return new Model(*this); }
  };
  static constexpr std::size_t kBuf = 32;
  alignas(std::max_align_t) unsigned char buf_[kBuf];
  Concept* self_ = nullptr;
  bool on_heap() const { return reinterpret_cast<const unsigned char*>(self_) != buf_; }
  void destroy() { if (!self_) return; if (on_heap()) delete self_; else self_->~Concept(); self_ = nullptr; }

 public:
  template <class K, class = std::enable_if_t<!std::is_same_v<std::decay_t<K>, AnyKernel>>>
  AnyKernel(K k) {
    using M = Model<std::decay_t<K>>;
    if constexpr (sizeof(M) <= kBuf && alignof(M) <= alignof(std::max_align_t)) self_ = ::new (buf_) M(std::move(k));
    else self_ = new M(std::move(k));
  }
  AnyKernel(const AnyKernel& o) : self_(o.on_heap() ? o.self_->clone_heap() : o.self_->clone_into(buf_)) {}
  AnyKernel& operator=(AnyKernel o) { destroy(); self_ = o.on_heap() ? std::exchange(o.self_, nullptr) : o.self_->clone_into(buf_); return *this; }
  ~AnyKernel() { destroy(); }
  double run(double x) const { return self_->run(x); }
  bool is_inline() const { return !on_heap(); }
};

//!
//! ### 4. Policy-based design
//!

struct NoCheck { static void check(std::size_t, std::size_t) {} };
struct BoundsCheck {
  static void check(std::size_t i, std::size_t n) { if (i >= n) throw std::out_of_range("tile index"); }
};
struct HeapStorage { std::vector<float> data; explicit HeapStorage(std::size_t n) : data(n) {} float* ptr() { return data.data(); } };
template <std::size_t N> struct InlineStorage { float data[N]{}; explicit InlineStorage(std::size_t) {} float* ptr() { return data; } };

template <class Storage, class Check = NoCheck>
class Tile : private Storage {             // policies combined at compile time, zero overhead
 public:
  explicit Tile(std::size_t n) : Storage(n), n_(n) {}
  float& at(std::size_t i) { Check::check(i, n_); return this->ptr()[i]; }
 private:
  std::size_t n_;
};

//!
//! Each combination is a separate type with everything inlined: `NoCheck::check` compiles to nothing. The standard library uses the idea everywhere: allocators, comparators, hashers, char traits, `std::unique_ptr`'s deleter. Downsides: combinatorial instantiations and types that differ only by policy can't be mixed without templates or type erasure (which is what PMR addresses for allocators, [STL internals](12-stl-internals.md)).
//!
//! ### 5. Strong types
//!

template <class Tag> struct Strong {
  std::size_t v;
  constexpr explicit Strong(std::size_t x) : v(x) {}
  friend constexpr Strong operator+(Strong a, Strong b) { return Strong{a.v + b.v}; }
  friend constexpr bool operator==(Strong, Strong) = default;
};
using Bytes = Strong<struct BytesTag>;
using Elements = Strong<struct ElementsTag>;
constexpr Bytes to_bytes(Elements e, std::size_t elem_size) { return Bytes{e.v * elem_size}; }
void dma(Bytes) {}                         // dma(Elements{64}) doesn't compile

//!
//! Wrapping a primitive in a distinct type with an `explicit` constructor turns unit mistakes (bytes vs elements, rows vs columns, host vs device addresses, nanoseconds vs cycles) into compile errors at zero run-time cost. `std::chrono::duration` is the standard library's best example. `enum class` does the same for flags and IDs.
//!
//! ### 6. Scope guards
//!

template <class F> class ScopeExit {
  F f_; bool active_ = true;
 public:
  explicit ScopeExit(F f) : f_(std::move(f)) {}
  ~ScopeExit() { if (active_) f_(); }
  void dismiss() { active_ = false; }
  ScopeExit(const ScopeExit&) = delete;
  ScopeExit& operator=(const ScopeExit&) = delete;
};

bool upload_with_rollback(bool fail, std::vector<std::string>& log) {
  ScopeExit rollback([&] { log.push_back("undo partial upload"); });
  log.push_back("upload");
  if (fail) return false;      // early exit: rollback runs
  rollback.dismiss();          // success: keep the changes
  return true;
}

//!
//! RAII for one-off cleanup or transactional rollback without writing a class each time. Variants: `scope_exit` (always), `scope_fail` (only during unwinding, via `std::uncaught_exceptions()`), `scope_success`, proposed in the Library Fundamentals TS v3. MLIR's `OpBuilder::InsertionGuard` and LLVM's `make_scope_exit` are common examples.
//!
//! ### 7. Passkey, NVI and hidden friends
//!
//! **Passkey:** give a constructor a parameter of a type only one class can create, so the constructor can be public (usable by `std::make_unique`/`make_shared`) yet callable only by that class:

class Device;
class Key { friend class Device; Key() = default; };   // only Device can make a Key
class Buffer {
 public:
  Buffer(Key, int bytes) : bytes_(bytes) {}            // public, but needs a Key
  int bytes() const { return bytes_; }
 private:
  int bytes_;
};
class Device {
 public:
  std::unique_ptr<Buffer> alloc(int bytes) { return std::make_unique<Buffer>(Key{}, bytes); }
};

//!
//! **Non-virtual interface (NVI):** the public function is non-virtual and calls a private virtual; the base enforces pre/post-conditions, locking or timing around every override ([classes](03-classes-and-raii.md)).
//!
//! **Hidden friends:** define operators as `friend` functions inside the class body. They're found only by ADL on that type, which keeps overload sets small and compile times down ([language core](01-language-core.md)).
//!
//! ### 8. Copy-on-write (and why it went away)
//!
//! COW shares one buffer between copies and copies only on the first write. It made copying cheap for pre-C++11 strings, but needs an atomic reference count and checks on every potential write, and it conflicts with the standard's rules for `std::string` iterators and references. C++11 effectively banned it for `std::string` (GCC 5's ABI change), replacing it with SSO plus move semantics. COW is still useful for large immutable data shared across threads (Qt containers, persistent data structures).
//!
//! ### 🔬 P2: Details for deep rounds
//!
//! **Hand-rolled vtables.** Instead of a `Concept` with virtual functions, store a pointer to a `static constexpr` table of function pointers (`{call, copy, destroy}`) generated per type. This avoids a vptr in each model, allows putting the table pointer and the small buffer side by side, and is how libc++'s `std::function` and many high-performance erasures are built. Sean Parent's "Inheritance Is The Base Class of Evil" talk and the Dyno and Boost.TypeErasure libraries explore the design space.
//!
//! **`propagate_const`.** In a pimpl class, a `const` member function sees `const std::unique_ptr<Impl>`, but `*impl_` is still mutable. `std::experimental::propagate_const<std::unique_ptr<Impl>>` makes constness propagate through the pointer.
//!
//! **Fast pimpl.** Reserve aligned inline storage for `Impl` in the public class (`alignas(16) std::byte storage_[64]`) and `static_assert` the size in the .cpp: no allocation, but the size is now part of the ABI again.
//!
//! **Erasure at module boundaries.** Large codebases often use templates inside a component (speed) and type erasure at its public API (stable ABI, fast builds): e.g. a kernel library that is fully templated internally but exposes `run(const KernelArgs&)` with an erased callback for epilogues.
//!
//! ## In my work
//!
//! - **Runtime APIs** (XRT-style `xrt::device`, `xrt::bo`, `xrt::kernel`) are pimpl classes holding `shared_ptr`s to implementation objects: users get value types with stable ABI while the driver-facing internals change between releases.
//! - **MLIR** uses type erasure pervasively: `Operation*` plus `OpInterface`s (concept/model pairs generated by TableGen) let passes call `getEffects()` or `getTiledImplementation()` on ops from any dialect; `TypeID` and `AnyValue`-style handles erase concrete types. `llvm::function_ref` and `unique_function` are erased callables.
//! - **Kernel libraries** use policy-based templates for epilogues, layouts and data types internally, then dispatch from run-time descriptors through a small table.
//! - **Strong types** for device vs host addresses and byte vs element counts catch a classic class of DMA bugs at compile time.
//!
//! Prompt: if you were designing the public C++ API of an NPU runtime that must stay ABI-stable for years, which idioms would you use at the boundary, and what would stay templated inside?
//!
//! ## Across the industry
//!
//! | Idiom | C++ | Elsewhere |
//! |---|---|---|
//! | hide implementation | pimpl | C opaque handles (`typedef struct ctx ctx;`), Swift resilient types, Rust private fields + crates |
//! | type erasure | concept/model, `std::function` | Rust `dyn Trait` (fat pointer: data + vtable), Go interfaces (itab + data), Java interfaces |
//! | policies | template parameters | Rust generics + traits |
//! | strong types | wrapper structs, `enum class` | Rust newtypes, Haskell `newtype`, units in F# |
//! | scope guard | RAII class | Go/Zig/Swift `defer`, Python `with` |
//!
//! Rust's `dyn Trait` and Go's interfaces are type erasure built into the language: the "fat pointer" is exactly the `Concept*` plus a vtable pointer, stored next to the data pointer.
//!
//! ## Gotchas
//!
//! - Pimpl with `~T() = default;` (or no destructor) in the header: "incomplete type" errors.
//! - Pimpl copy constructor forgotten: the generated one is deleted (unique_ptr), or worse, shallow if you used `shared_ptr` without meaning to share.
//! - Type erasure with a forwarding-reference constructor template (`template <class K> AnyKernel(K&&)`): for a non-const `AnyKernel` lvalue it beats the copy constructor, so copying silently wraps an `AnyKernel` inside another one. Constrain it (`!std::is_same_v<std::decay_t<K>, AnyKernel>`).
//! - SBO types whose inline objects aren't `noexcept`-movable: containers of them copy on growth.
//! - Scope guards whose lambda captures by reference something that dies before the guard.
//! - Policy explosion: every combination is a new instantiation.
//!

//@ hide
int main() {
  lab::section("pimpl");
  Runtime rt(3);
  rt.submit(10);
  Runtime moved = std::move(rt);
  CHECK(moved.submit(11) == 2 && moved.device() == 3);
  CHECK(sizeof(Runtime) == sizeof(void*));             // the header's layout never changes

  lab::section("simple type erasure");
  std::vector<simple::AnyKernel> chain{Scale{2.0}, Bias{1.0}};
  double y = 5.0;
  for (const auto& k : chain) y = k.run(y);
  CHECK(y == 11.0);

  lab::section("type erasure with SBO");
  int before = g_news;
  std::vector<AnyKernel> pipeline;
  pipeline.reserve(3);
  int after_reserve = g_news;
  pipeline.emplace_back(Scale{2.0});
  pipeline.emplace_back(Bias{1.0});
  int small_allocs = g_news - after_reserve;
  Lut lut{}; lut.table[5] = 42.0;
  pipeline.emplace_back(lut);
  int big_allocs = g_news - after_reserve - small_allocs;
  double x = 5.0;
  for (const auto& k : pipeline) x = k.run(x);         // (5*2)+1 = 11 → table[11 & 15] = 0
  CHECK(small_allocs == 0 && big_allocs == 1);
  CHECK(pipeline[0].is_inline() && !pipeline[2].is_inline());
  CHECK(x == 0.0 && AnyKernel(lut).run(5.0) == 42.0);
  AnyKernel copy = pipeline[0];                        // value semantics: deep copy
  CHECK(copy.run(3.0) == 6.0);
  (void)before;

  lab::section("policy-based design");
  Tile<InlineStorage<16>> fast(16);
  Tile<HeapStorage, BoundsCheck> safe(16);
  fast.at(3) = 1.0f;
  safe.at(3) = 2.0f;
  CHECK(fast.at(3) == 1.0f && safe.at(3) == 2.0f);
  try { safe.at(16); CHECK(false); } catch (const std::out_of_range&) { CHECK(true); }
  CHECK(sizeof(Tile<InlineStorage<16>>) == 16 * sizeof(float) + sizeof(std::size_t));

  lab::section("strong types");
  constexpr Bytes b = to_bytes(Elements{64}, 2);
  static_assert(b == Bytes{128} && b + Bytes{64} == Bytes{192});
  dma(b);
  CHECK(!(std::is_convertible_v<Elements, Bytes>) && !(std::is_convertible_v<std::size_t, Bytes>));

  lab::section("scope guard");
  std::vector<std::string> trace;
  {
    ScopeExit restore([&] { trace.push_back("restored"); });
    trace.push_back("work");
  }
  {
    ScopeExit rollback([&] { trace.push_back("rolled back"); });
    trace.push_back("commit");
    rollback.dismiss();                                 // success: don't roll back
  }
  CHECK((trace == std::vector<std::string>{"work", "restored", "commit"}));

  std::vector<std::string> ulog;
  CHECK(!upload_with_rollback(true, ulog) && upload_with_rollback(false, ulog));
  CHECK((ulog == std::vector<std::string>{"upload", "undo partial upload", "upload"}));

  lab::section("passkey");
  Device dev;
  auto buf = dev.alloc(4096);
  CHECK(buf->bytes() == 4096);
  CHECK(!(std::is_default_constructible_v<Key>));       // outsiders can't make a Key

  return lab::finish();
}
//@ show

//! ## Lab
//!
//! **This page is the lab.** It's generated from [`15-idioms.cpp`](15-idioms.cpp), and every code block above is compiled from that file. Its hidden `main()` checks the pimpl `Runtime` (one pointer in size), both `AnyKernel`s (with the small buffer: two inline kernels, one heap kernel, value copies), the policy-based `Tile`, `Bytes`/`Elements`, the scope guard with rollback, and the passkey-protected constructor.
//!
//! Try:
//! 1. Move `Runtime::~Runtime() = default;` above the definition of `Runtime::Impl`. Read the error.
//! 2. Change `AnyKernel`'s constructor to `template <class K> AnyKernel(K&& k)` (forwarding, using `std::decay_t<K>` for the model) without the `enable_if`, then copy a non-const `AnyKernel`. Which constructor runs, and what does the copy contain?
//! 3. Shrink `kBuf` to 8. Which kernels now allocate?
//!
//! ## Recall
//! - Q:: What does pimpl give you? ;; A:: A stable class layout/ABI (one pointer) and a compile firewall: internals change without recompiling users.
//! - Q:: Why must a pimpl class's destructor be defined in the .cpp? ;; A:: unique_ptr<Impl> needs Impl complete where it's destroyed; defining the destructor where Impl is defined satisfies that.
//! - Q:: Costs of pimpl? ;; A:: A heap allocation per object, an indirection per call, no inlining across the boundary, and hand-written copying.
//! - Q:: Describe the structure of type erasure. ;; A:: An internal abstract Concept interface, a templated Model<T> implementing it for each concrete T, and an outer value type holding a Concept* (or the model in a small buffer), created by a templated constructor.
//! - Q:: Name four standard types that use type erasure. ;; A:: std::function, std::any, std::move_only_function, std::shared_ptr (deleter), also std::format's argument storage.
//! - Q:: What is small-buffer optimisation and its trade-off? ;; A:: Storing small objects inside the owner instead of on the heap: no allocation and better locality, but a bigger owner and moves that copy bytes.
//! - Q:: What is policy-based design? ;; A:: Passing behaviours (storage, checking, allocation) as template parameters so each combination is a separate, fully inlined type chosen at compile time.
//! - Q:: What problem do strong types solve? ;; A:: Mixing values with the same representation but different meanings (bytes vs elements); distinct types with explicit constructors make it a compile error.
//! - Q:: What is the passkey idiom? ;; A:: A public constructor that takes a parameter of a type only one friend class can construct, restricting who can call it while still working with make_unique.
//! - Q:: Why did std::string stop using copy-on-write? ;; A:: C++11's rules on iterator/reference invalidation and thread safety effectively forbid it; SSO plus moves replaced it (GCC 5 ABI change).
//!
//! ## You can now…
//! - [ ] Implement pimpl correctly, including where the destructor and moves are defined
//! - [ ] Implement type erasure with value semantics and a small buffer
//! - [ ] Explain SBO trade-offs and where the standard library uses it
//! - [ ] Use policy-based design, strong types, scope guards and passkeys
//! - [ ] Choose between templates, virtual functions and type erasure for an API
//!
//! ## References
//! - S. Parent, "Inheritance Is The Base Class of Evil" (GoingNative 2013)
//! - H. Sutter, GotW #100/#101 "Compilation Firewalls"
//! - A. Alexandrescu, *Modern C++ Design* (policy-based design)
