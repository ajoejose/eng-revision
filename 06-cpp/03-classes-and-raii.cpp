//! ---
//! title: "Classes and RAII"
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
// 03-classes-and-raii.md, and CMake (labs/cpp) builds and runs it as a test.
//   g++ -std=c++23 -O2 -pthread 06-cpp/03-classes-and-raii.cpp -latomic && ./a.out
#include <algorithm>
#include <compare>
#include <cstddef>
#include <cstdlib>
#include <memory>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

#include "../labs/cpp/lab.hpp"

// A fake device allocator so leaks are countable, and a failure can be injected.
namespace dev {
int live = 0;
int fail_countdown = -1;  // 0 → the next alloc throws, 1 → the one after, ...
void* last = nullptr;
void* alloc(std::size_t n) {
  if (fail_countdown >= 0 && fail_countdown-- == 0) throw std::bad_alloc();
  ++live;
  return last = std::malloc(n);
}
void free(void* p) { --live; std::free(p); }
}  // namespace dev
void* dev_alloc(std::size_t n) { return dev::alloc(n); }
void dev_free(void* p) { dev::free(p); }
struct Stream { int launched = 0; };
//@ show

//!
//! # Classes and RAII
//!
//! > **Prereqs:** [language core](01-language-core.md), [error handling](02-error-handling.md) · **Home of:** RAII, special member functions and when they're generated, rule of 0/3/5, copy-and-swap, operator overloading and `<=>`, inheritance, virtual functions, multiple and virtual inheritance, `dynamic_cast` · **Used by:** [value categories and move](04-value-categories-and-move.md), [smart pointers](05-smart-pointers-and-ownership.md), [object model](06-object-model-and-abi.md), [idioms](15-idioms.md)
//!
//! ## ⚡ 2-minute version
//! <!-- p0:start -->
//! **TL;DR**
//! - **RAII**: acquire a resource in a constructor, release it in the destructor. Destructors run on every exit path, including exceptions, so cleanup can't be forgotten. Locks, files, heap memory, device buffers and DMA channels should all be RAII objects.
//! - Six **special members**: default ctor, destructor, copy ctor, copy assignment, move ctor, move assignment. **Declaring a destructor or a copy operation silently removes the implicit moves** (moves then fall back to copies); declaring a move operation deletes the implicit copies.
//! - **Rule of 0**: hold resources only in RAII members and declare no special members. **Rule of 5**: if you manage a resource by hand, write all five (copy may be `= delete`).
//! - A polymorphic base needs a **public virtual destructor** (or a protected non-virtual one); otherwise `delete base_ptr` on a derived object is undefined behaviour.
//! - In constructors and destructors, virtual calls dispatch to the class **currently being built or destroyed**, not the most-derived override. Default arguments of virtual functions come from the **static** type.
//!
//! **Must-know rules**
//! - Members are initialised in **declaration order**, whatever order the initialiser list says; destroyed in reverse.
//! - If a constructor throws, already-built members and bases are destroyed; the object's destructor does **not** run.
//!
//! <details><summary><b>Top 3 questions</b> (answer out loud before opening)</summary>
//!
//! 1. *What is RAII and why is it exception-safe?* — Resource lifetime is tied to an object's lifetime. When an exception unwinds the stack, destructors of fully constructed objects run, so every resource acquired so far is released without explicit cleanup code. It also handles early returns and `break`s.
//! 2. *Write a move-only RAII wrapper for a device buffer.* — Constructor allocates; destructor frees if non-null; copy constructor and copy assignment `= delete`; move constructor steals the pointer with `std::exchange(o.ptr_, nullptr)`; move assignment frees its own buffer, steals, handles self-move; both moves `noexcept`. (Code below.)
//! 3. *Why does a base class need a virtual destructor?* — `delete` through a `Base*` calls the destructor of the static type unless it's virtual. For a `Derived` object that's undefined behaviour: in practice the derived part is never destroyed (leaks its resources) and the wrong size may be passed to `operator delete`.
//!
//! </details>
//! <!-- p0:end -->
//!
//! ---
//!
//! ## Why it exists
//!
//! Resources (memory, files, sockets, locks, device buffers, DMA channels, profiling counters) must be released exactly once, on every path through the code: normal return, early return, `break`, and exceptions. Hand-written cleanup gets this wrong as soon as a function has more than one exit, and C's `goto cleanup` pattern doesn't compose. C++ solves it with deterministic destructors: tie the resource to an object and the compiler guarantees release when the object's scope ends. Classes also enforce **invariants** (a buffer's size always matches its allocation) by controlling every way an object is created, copied, moved and destroyed. This is the foundation of idiomatic C++ and the first thing C++ interviews probe.
//!
//! ## Mental model
//!
//! A hotel key card that deactivates when you check out. You don't have to remember to return access; leaving the hotel (the object's scope ending) does it automatically, by whichever exit you take.
//!
//! ```
//!  scope {                                   on any exit (return, break, throw)
//!    DeviceBuffer a(1 MB);   ── acquire ──►    ~c()  release
//!    DeviceBuffer b(1 MB);   ── acquire ──►    ~b()  release      reverse order
//!    DeviceBuffer c(1 MB);   ── throws! ──►    (c never existed: no ~c)
//!  }                                           ~a()  release
//! ```
//!
//! **Where the analogy breaks:** objects can be moved. Ownership of the key card passes to someone else, and the original holder is left with nothing to deactivate. That's why a moved-from RAII object must be in a state whose destructor does nothing.
//!
//! ## Core concepts
//!
//! ### 1. Classes, invariants and construction
//!
//! A class bundles data with the operations that keep it valid. `struct` and `class` differ only in default access (public vs private). Convention: `struct` for passive data with no invariants, `class` when members are private and functions maintain an invariant.
//!

class Tile {
 public:
  explicit Tile(int rows, int cols)          // explicit: no implicit int→Tile
      : rows_(rows), cols_(cols), data_(area(rows, cols)) {}
  Tile() : Tile(16, 16) {}                   // delegating constructor
  int size() const { return rows_ * cols_; }  // const: doesn't change the object
  int version() const { return version_; }
 private:
  static std::size_t area(int r, int c) {    // validate BEFORE data_ allocates:
    if (r <= 0 || c <= 0) throw std::invalid_argument("empty tile");   // a negative size
    return static_cast<std::size_t>(r) * static_cast<std::size_t>(c);  // would become huge
  }
  int rows_, cols_;
  std::vector<float> data_;
  int version_ = 0;                          // default member initialiser
};

//!
//! - **Initialisation order is declaration order**, not the order in the member-initialiser list. Above, if `data_` were declared before `rows_`, it would be built from uninitialised values. Compile with `-Wall` (`-Wreorder`) and keep both orders the same.
//! - Initialise in the list, not by assignment in the body: members are already default-constructed by the time the body runs, so assignment does the work twice and doesn't work at all for references, `const` members and types without a default constructor.
//! - Mark single-argument constructors **`explicit`** unless implicit conversion is the point (`std::string` from `const char*`). Otherwise `void f(Tile); f(16);` compiles.
//! - **Validate before members allocate.** Members are built before the constructor body runs, so a check in the body comes too late: `Tile(-1, 16)` would first try to allocate `-16` elements, converted to a huge `size_t`, and throw `length_error` instead of your `invalid_argument`. Validate in a helper called from the initialiser list, as `area()` does above.
//!
//! ### 2. RAII
//!

class DeviceBuffer {                       // RAII for an accelerator allocation
 public:
  DeviceBuffer() = default;
  explicit DeviceBuffer(std::size_t bytes) : ptr_(dev_alloc(bytes)), size_(bytes) {}
  ~DeviceBuffer() { reset(); }

  DeviceBuffer(const DeviceBuffer&) = delete;              // copying would double-free
  DeviceBuffer& operator=(const DeviceBuffer&) = delete;

  DeviceBuffer(DeviceBuffer&& o) noexcept                  // steal, leave o empty
      : ptr_(std::exchange(o.ptr_, nullptr)), size_(std::exchange(o.size_, 0)) {}
  DeviceBuffer& operator=(DeviceBuffer&& o) noexcept {
    if (this != &o) {
      reset();                                             // release what we hold
      ptr_ = std::exchange(o.ptr_, nullptr);
      size_ = std::exchange(o.size_, 0);
    }
    return *this;
  }

  void* get() const noexcept { return ptr_; }
  std::size_t size() const noexcept { return size_; }
  explicit operator bool() const noexcept { return ptr_ != nullptr; }
 private:
  void reset() noexcept { if (ptr_) { dev_free(ptr_); ptr_ = nullptr; size_ = 0; } }
  void* ptr_ = nullptr;
  std::size_t size_ = 0;
};

//!
//! The design checklist for any RAII type:
//! 1. **Who owns it?** Exclusive ownership → move-only (like `unique_ptr`). Shared → reference counting ([smart pointers](05-smart-pointers-and-ownership.md)). Copyable → deep copy.
//! 2. **What is the empty state?** A moved-from or default-constructed object must be destructible and assignable (`ptr_ == nullptr`).
//! 3. **Can release fail?** Destructors must not throw. If release can fail meaningfully (flush, sync), add an explicit `close()` returning an error and make the destructor a best-effort fallback.
//! 4. **Are the moves `noexcept`?** They should be, or containers will copy (or fail to compile for move-only types).
//!
//! Composing RAII members gives exception safety for free:
//!

struct GemmBuffers {
  DeviceBuffer a, b, c;
  explicit GemmBuffers(std::size_t n) : a(n), b(n), c(n) {}  // if c's alloc throws, b and a are freed
};

struct LeakyPair {                       // DON'T: two raw resources in one class
  void *p1, *p2;
  LeakyPair() : p1(dev_alloc(8)), p2(dev_alloc(8)) {}   // p2 throws → p1 leaks:
  ~LeakyPair() { dev_free(p1); dev_free(p2); }          // destructor never runs
};

//!
//! The lab shows both: `GemmBuffers` ends with zero live allocations after the third allocation throws; `LeakyPair` leaks one.
//!
//! Small RAII helpers worth knowing: a **scope guard** (`ScopeExit` that runs a lambda in its destructor, for one-off cleanup), and `std::unique_ptr` with a custom deleter for C handles (`unique_ptr<FILE, decltype(&fclose)>`).
//!
//! ### 3. The special member functions and when they're generated
//!
//! The compiler can generate six members. What you declare changes what it generates:
//!
//! | You declare… | default ctor | destructor | copy ctor | copy assign | move ctor | move assign |
//! |---|---|---|---|---|---|---|
//! | nothing | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ |
//! | any constructor | ✗ | ✓ | ✓ | ✓ | ✓ | ✓ |
//! | destructor | ✓ | *yours* | ✓ (deprecated) | ✓ (deprecated) | **✗** | **✗** |
//! | copy ctor | ✗ | ✓ | *yours* | ✓ (deprecated) | **✗** | **✗** |
//! | copy assignment | ✓ | ✓ | ✓ (deprecated) | *yours* | **✗** | **✗** |
//! | move ctor | ✗ | ✓ | **deleted** | **deleted** | *yours* | ✗ |
//! | move assignment | ✓ | ✓ | **deleted** | **deleted** | ✗ | *yours* |
//!
//! ✓ = generated (defaulted), ✗ = not declared. (Table after Howard Hinnant.)
//!
//! The row that bites people is **destructor**: adding `~T() {}` (say, for logging) removes the implicit move constructor. Nothing fails to compile: `T b = std::move(a);` now picks the copy constructor, because `const T&` binds to an rvalue. The lab measures it: the same `std::move` gives one move for a rule-of-0 struct and one copy once a destructor is declared.
//!
//! - `= default` asks for the generated version explicitly (and documents intent). A defaulted special member can still be *trivial*; a user-provided `{}` never is, which matters for `memcpy`-ability and aggregate status ([object model](06-object-model-and-abi.md)).
//! - `= delete` removes a function from use; calls fail at compile time. It works on any function, e.g. `void f(double) = delete;` to block implicit conversions.
//! - A generated member is defined as deleted if a member or base can't do it (a class with a `unique_ptr` member has a deleted copy constructor).
//!
//! ### 4. Rule of 0, 3 and 5
//!
//! - **Rule of 0 (default choice):** hold resources only through RAII members (`std::vector`, `std::unique_ptr`, your `DeviceBuffer`) and declare none of the six. The generated members are correct and `noexcept` where possible.
//! - **Rule of 3 (C++98):** if you need a custom destructor, copy constructor or copy assignment, you need all three.
//! - **Rule of 5 (C++11):** add move constructor and move assignment, `noexcept`. If you write any of the five, write (or `= default`/`= delete`) all five so nothing is silently suppressed.
//!
//! **Copy-and-swap** writes a correct copy assignment with the strong guarantee in two lines:
//!

class Blob {
 public:
  explicit Blob(std::size_t n) : data_(new int[n]{}), n_(n) {}
  ~Blob() { delete[] data_; }
  Blob(const Blob& o) : data_(new int[o.n_]), n_(o.n_) { std::copy(o.data_, o.data_ + n_, data_); }
  Blob& operator=(Blob o) noexcept { swap(o); return *this; }  // copy made by the parameter
  void swap(Blob& o) noexcept { std::swap(data_, o.data_); std::swap(n_, o.n_); }
  int& operator[](std::size_t i) { return data_[i]; }
  std::size_t size() const { return n_; }
 private:
  int* data_; std::size_t n_;
};

//!
//! Taking the parameter by value makes the copy (or a move, if the argument is an rvalue) before entering the function, so a throwing copy leaves `*this` untouched. The swap commits, and the old state is destroyed with the parameter. Self-assignment is handled automatically. Cost: it always allocates, even when `*this` already had enough capacity to reuse, which is why `std::vector` doesn't use it.
//!
//! ### 5. Operator overloading and comparisons
//!
//! | Operator | Usually | Signature |
//! |---|---|---|
//! | `=` `[]` `()` `->` | member (required) | `T& operator=(const T&)`, `T& operator[](std::size_t i)` |
//! | `+=` `-=` … | member, returns `*this` | `T& operator+=(const T&)` |
//! | `+` `-` `==` `<<` | non-member (often a hidden friend) so both operands convert | `friend T operator+(T a, const T& b) { a += b; return a; }` |
//! | `<=>` | defaulted member (C++20) | `auto operator<=>(const T&) const = default;` |
//!
//! C++20's **three-way comparison** generates all six comparisons from one declaration:
//!

struct TileId {
  int row, col;
  auto operator<=>(const TileId&) const = default;  // also gives ==
};

//!
//! `operator==` is generated alongside a defaulted `<=>`; `a != b` is rewritten as `!(a == b)` and `a > b` as `(a <=> b) > 0`. The return type says the ordering's strength: `std::strong_ordering` (ints), `std::weak_ordering` (case-insensitive strings), `std::partial_ordering` (floats, because of NaN).
//!
//! Rules: keep operators unsurprising (`+` doesn't modify its operands), give `[]` a `const` overload, and don't overload `&&`, `||` or `,` (they lose short-circuiting and sequencing).
//!
//! ### 6. Inheritance and virtual functions
//!

struct Kernel {                                   // interface
  virtual ~Kernel() = default;                    // polymorphic base: virtual dtor
  virtual void run(Stream& s) = 0;                // pure virtual: Kernel is abstract
  virtual std::string name() const { return "kernel"; }
};
struct GemmKernel final : Kernel {                // final: no further derivation
  void run(Stream& s) override { ++s.launched; }  // override: compiler checks the signature
  std::string name() const override { return "gemm"; }
};
int launch_one(Stream& s) {
  std::unique_ptr<Kernel> k = std::make_unique<GemmKernel>();
  k->run(s);                                      // dynamic dispatch via the vtable
  return s.launched;
}

//!
//! - **Public inheritance** means "is-a" and must be substitutable (Liskov). Private inheritance means "implemented in terms of" (prefer a member). Protected is rare.
//! - `virtual` dispatches on the object's **dynamic type** through its vtable ([object model](06-object-model-and-abi.md)). Non-virtual calls use the static type and can be inlined.
//! - Always write **`override`**: without it, a mismatched signature (missing `const`, `int` vs `long`) silently declares a new function instead of overriding. `final` on a class or function also lets the compiler devirtualise.
//! - **Virtual destructor.** Either a public virtual destructor (objects deleted polymorphically) or a protected non-virtual one (derived objects never deleted through the base: mixins, CRTP bases).
//!
//! Five traps, all demonstrated in the lab:
//!

std::vector<std::string> calls;
struct Base {
  Base() { calls.push_back(std::string("ctor sees ") + name()); }
  virtual ~Base() { calls.push_back("~Base"); }
  virtual const char* name() const { return "Base"; }
  virtual int scale(int x = 1) const { return x; }
  void f(int) { calls.push_back("Base::f(int)"); }
};
struct Derived : Base {
  Derived() { calls.push_back(std::string("ctor sees ") + name()); }
  ~Derived() override { calls.push_back("~Derived"); }
  const char* name() const override { return "Derived"; }
  int scale(int x = 100) const override { return x * 2; }
  void f(double) { calls.push_back("Derived::f(double)"); }  // hides Base::f(int)
};

int five_traps() {
  Base* b = new Derived;  // 1. the Base constructor logs "ctor sees Base", not "Derived"
  int r = b->scale();     // 2. returns 2: Derived::scale with Base's default argument (1)
  Derived d;
  d.f(1);                 // 3. calls f(double); add `using Base::f;` to bring f(int) back
  Base copy = d;          // 4. slicing: copy is a Base, copy.name() says "Base"
  calls.push_back(copy.name());
  delete b;               // 5. fine only because ~Base is virtual
  return r;
}

//!
//! 1. **Virtual calls in constructors and destructors** go to the class whose constructor/destructor is running. While `Base()` runs, the `Derived` part doesn't exist yet, so the vptr points at `Base`'s vtable. Calling a pure virtual there is UB (usually "pure virtual method called" and abort).
//! 2. **Default arguments are bound statically**, from the type you call through. Don't give overrides different defaults.
//! 3. **Name hiding:** any member named `f` in the derived class hides *all* base overloads named `f`. Fix with `using Base::f;`.
//! 4. **Slicing:** copying a derived object into a base object keeps only the base part. Pass polymorphic objects by reference or pointer; make polymorphic bases non-copyable to catch it at compile time.
//! 5. **Missing virtual destructor:** UB on polymorphic delete.
//!
//! The **non-virtual interface (NVI)** pattern makes the public function non-virtual and calls a private virtual: the base can add checks, logging or timing around every override in one place.
//!
//! ### 7. Multiple and virtual inheritance
//!
//! A class can have several bases; each base subobject has its own vptr. The **diamond** problem: if `Readable` and `Writable` both derive from `Device`, then `ReadWrite : Readable, Writable` contains **two** `Device` subobjects, and `rw.id` is ambiguous.
//!

struct Device { int id; explicit Device(int i) : id(i) {} virtual ~Device() = default; };
struct Readable : virtual Device { Readable() : Device(1) {} };
struct Writable : virtual Device { Writable() : Device(2) {} };
struct ReadWrite : Readable, Writable { ReadWrite() : Device(3) {} };  // most-derived builds Device

//!
//! Virtual inheritance shares one base subobject, at a cost: the base is found through an offset stored in the vtable, so accessing its members is an extra indirection, and the most-derived class must initialise it. In practice, use multiple inheritance for **interfaces** (abstract classes with no data) and avoid data in diamond bases.
//!
//! ### 8. `dynamic_cast` and RTTI
//!
//! `dynamic_cast<Derived*>(base_ptr)` checks the dynamic type at run time: it returns `nullptr` on failure for pointers and throws `std::bad_cast` for references. It needs a polymorphic type (at least one virtual function) and RTTI. Cost: a walk of the type hierarchy using `type_info` comparisons, typically tens of nanoseconds, more with deep or multiple inheritance. Frequent downcasting usually means a missing virtual function. Codebases built with `-fno-rtti` (LLVM, many embedded) use their own `isa<>`/`dyn_cast<>` based on a kind enum stored in the object, which is a single integer compare.
//!
//! ### 9. Standard RAII types
//!
//! | Resource | Type |
//! |---|---|
//! | exclusive heap object | `std::unique_ptr<T>` |
//! | shared heap object | `std::shared_ptr<T>` |
//! | dynamic array / string | `std::vector<T>`, `std::string` |
//! | mutex | `std::lock_guard`, `std::scoped_lock`, `std::unique_lock` |
//! | thread | `std::jthread` (joins in its destructor) |
//! | file | `std::fstream` |
//! | C handle | `std::unique_ptr<Handle, Deleter>` |
//!
//! ### 🔬 P2: Details that come up in deep rounds
//!
//! **Trivial vs user-provided.** `T() = default;` on first declaration keeps `T` trivially default-constructible (and an aggregate if it otherwise qualifies, though C++20 made any user-declared constructor disqualify aggregates). `T() {}` is user-provided: no longer trivial, so `std::is_trivially_copyable` and `memcpy`-based optimisations in `std::vector` may be lost, and `T t{};` no longer zero-initialises members.
//!
//! **Function-try-blocks.**
//! ```cpp
//! Widget::Widget() try : buf_(alloc()) { ... }
//! catch (const std::exception& e) { log(e.what()); }   // rethrown automatically
//! ```
//! The only way to catch an exception from the member-initialiser list. You can't "recover": the object failed to construct.
//!
//! **Explicit object parameter (C++23, "deducing this").** `void f(this Self&& self)` lets one member template serve `const`, non-const, lvalue and rvalue calls, replaces the four-overload `operator[]` boilerplate, enables recursive lambdas and gives CRTP without templates on the class.
//!
//! **Move assignment and self-move.** `x = std::move(x)` must leave `x` valid. The `if (this != &o)` check in `DeviceBuffer` handles it; without it, `reset()` frees the buffer and then steals a dangling pointer from itself. The standard library only requires that self-move leaves a valid but unspecified state.
//!
//! **Copy elision interacts with RAII.** Returning a move-only RAII type by value (`return DeviceBuffer(n);`) works even without a move constructor in C++17, because a prvalue initialises the result directly ([value categories](04-value-categories-and-move.md)). `return local;` needs a move constructor (or NRVO).
//!
//! **Ref-qualified members.** `std::vector<int> data() &&;` can be called only on rvalues, so a getter can move its member out of a temporary instead of copying (`make_tile().data()`).
//!
//! ## In my work
//!
//! Accelerator runtimes are a showcase for RAII:
//! - **Device buffers** (`xrt::bo`-style objects): allocated in the constructor, freed in the destructor, move-only or reference-counted. A failed kernel launch can't leak device memory because the buffer is freed on unwind.
//! - **Kernel and context handles:** a hardware context must outlive every buffer and run created from it. Encode this by having each child hold a `shared_ptr` to its context (shared ownership of the parent), so destruction order is correct by construction.
//! - **Locks and profiling scopes:** `std::scoped_lock` around command-queue submission; a scope timer that records elapsed time in its destructor around each phase (pack, DMA, run, sync).
//! - **Compiler code:** MLIR's `OpBuilder::InsertionGuard` restores the builder's insertion point in its destructor, a scope guard you use in almost every rewrite pattern.
//!
//! Prompts:
//! - Which runtime objects should be move-only (buffer, run handle) and which shared (context, device)? What breaks if a buffer outlives its device?
//! - How would you make it impossible to call `sync()` on a moved-from buffer? (Hint: check in debug builds, or design the API so the moved-from state can't be reached.)
//!
//! ## Across the industry
//!
//! | | C++ RAII | Rust | Go / Java / Python | C |
//! |---|---|---|---|---|
//! | Cleanup | destructors, deterministic, scope-based | `Drop`, deterministic, ownership enforced by the compiler | GC for memory; `defer` / try-with-resources / `with` for other resources | manual, `goto cleanup` |
//! | Moved-from object | valid but unspecified, destructor still runs | unusable (compile error), no destructor | n/a | n/a |
//! | Polymorphism | virtual functions, vtable per class | trait objects (`dyn Trait`), vtable in the fat pointer | interfaces / virtual by default | function-pointer tables by hand |
//!
//! ## Gotchas
//!
//! - **Missing virtual destructor** in a polymorphic base.
//! - **Declaring a destructor (even empty) removes implicit moves**: moves silently become copies.
//! - **Initialiser list order ≠ initialisation order.**
//! - **Self-assignment** in hand-written copy/move assignment.
//! - **Throwing from a destructor** terminates (destructors are `noexcept`).
//! - **Two raw resources in one class**: the first leaks if the second acquisition throws.
//! - **Calling virtual functions in constructors/destructors** doesn't reach the derived override.
//! - **Different default arguments** in an override.
//! - **Name hiding** of base overloads.
//! - **Slicing** when passing polymorphic objects by value.
//! - **Missing `override`**: a typo creates a new virtual instead of overriding.
//!

//@ hide
// ---- member initialisation order -------------------------------------------
std::vector<std::string> order;
struct Noisy { explicit Noisy(const char* n) { order.push_back(n); } };
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wreorder"
struct InitOrder {
  Noisy first, second;
  InitOrder() : second("second"), first("first") {}  // list order is ignored (-Wreorder warns)
};
#pragma GCC diagnostic pop

// ---- what the compiler still generates ---------------------------------------
struct Counted {
  static inline int copies = 0, moves = 0;
  Counted() = default;
  Counted(const Counted&) { ++copies; }
  Counted(Counted&&) noexcept { ++moves; }
};
struct WithDtor {            // user-declared destructor → no implicit move
  Counted c;
  ~WithDtor() {}
};
struct Plain { Counted c; };  // rule of 0 → implicit move

int main() {
  lab::section("RAII: no leaks on any path");
  {
    DeviceBuffer a(64);
    DeviceBuffer b = std::move(a);
    CHECK(!a && b && dev::live == 1);
    DeviceBuffer c(32);
    c = std::move(b);  // c's old buffer freed first
    CHECK(dev::live == 1 && c.size() == 64);
  }
  CHECK(dev::live == 0);
  dev::fail_countdown = 2;  // the third allocation throws
  try { GemmBuffers g(8); } catch (const std::bad_alloc&) {}
  CHECK(dev::live == 0);    // a and b were destroyed during unwinding
  dev::fail_countdown = 1;  // LeakyPair's second allocation throws
  try { LeakyPair lp; } catch (const std::bad_alloc&) {}
  CHECK(dev::live == 1);    // p1 leaked: ~LeakyPair never runs for a half-built object
  dev::free(dev::last);     // clean up so the leak checker stays quiet

  lab::section("constructors, delegation, explicit");
  Tile t;
  CHECK(t.size() == 256 && t.version() == 0);
  try { Tile bad(-1, 16); CHECK(false); } catch (const std::invalid_argument&) { CHECK(true); }
  CHECK(!(std::is_convertible_v<int, Tile>));
  Stream s;
  CHECK(launch_one(s) == 1);

  lab::section("members initialise in declaration order");
  InitOrder io; (void)io;
  CHECK((order == std::vector<std::string>{"first", "second"}));

  lab::section("a user-declared destructor silently disables moves");
  Plain p1; Plain p2 = std::move(p1); (void)p2;
  WithDtor w1; WithDtor w2 = std::move(w1); (void)w2;
  std::printf("  Plain: %d moves; WithDtor: %d copies\n", Counted::moves, Counted::copies);
  CHECK(Counted::moves == 1 && Counted::copies == 1);
  CHECK(std::is_move_constructible_v<WithDtor>);  // still "movable": the copy ctor binds rvalues
  CHECK(!std::is_trivially_copyable_v<WithDtor>);
  CHECK(!std::is_copy_constructible_v<DeviceBuffer> && std::is_nothrow_move_constructible_v<DeviceBuffer>);

  lab::section("copy-and-swap handles self-assignment");
  Blob x(4); x[0] = 7;
  Blob y(2);
  y = x;
  x[0] = 9;
  CHECK(y.size() == 4 && y[0] == 7);  // deep copy
  Blob& alias = y;
  y = alias;  // self-assignment through an alias
  CHECK(y[0] == 7);

  lab::section("virtual dispatch, constructors, destructors");
  {
    std::unique_ptr<Base> b = std::make_unique<Derived>();
    CHECK(std::string(b->name()) == "Derived");
    CHECK(b->scale() == 2);  // Derived::scale, but Base's default argument (1)!
  }
  CHECK((calls == std::vector<std::string>{"ctor sees Base", "ctor sees Derived", "~Derived", "~Base"}));

  lab::section("the five traps in one function");
  calls.clear();
  CHECK(five_traps() == 2);
  CHECK(calls[0] == "ctor sees Base" && calls[1] == "ctor sees Derived");
  CHECK(std::find(calls.begin(), calls.end(), "Base") != calls.end());  // the sliced copy's name()

  lab::section("name hiding");
  calls.clear();
  Derived d;
  calls.clear();
  d.f(1);  // Derived::f(double) hides Base::f(int): 1 converts to double
  CHECK(calls.back() == "Derived::f(double)");
  d.Base::f(1);
  CHECK(calls.back() == "Base::f(int)");

  lab::section("slicing");
  Base sliced = d;  // copies only the Base part; vptr is Base's
  CHECK(std::string(sliced.name()) == "Base");

  lab::section("dynamic_cast");
  Base* bp = &d;
  CHECK(dynamic_cast<Derived*>(bp) != nullptr);
  Base plain;
  Base* pp = &plain;
  CHECK(dynamic_cast<Derived*>(pp) == nullptr);
  try { (void)dynamic_cast<Derived&>(*pp); CHECK(false); } catch (const std::bad_cast&) { CHECK(true); }

  lab::section("virtual inheritance: one shared base");
  ReadWrite rw;
  CHECK(rw.id == 3);  // Readable's and Writable's Device(...) initialisers are ignored
  CHECK(static_cast<Readable&>(rw).id == static_cast<Writable&>(rw).id);
  CHECK(&static_cast<Device&>(static_cast<Readable&>(rw)) == &static_cast<Device&>(static_cast<Writable&>(rw)));

  lab::section("defaulted <=>");
  CHECK((TileId{0, 5} < TileId{1, 0}));
  CHECK((TileId{2, 3} == TileId{2, 3}));
  CHECK((TileId{2, 3} <=> TileId{2, 4}) < 0);

  return lab::finish();
}
//@ show

//! ## Lab
//!
//! **This page is the lab.** It's generated from [`03-classes-and-raii.cpp`](03-classes-and-raii.cpp), and every code block above is compiled from that file. Its hidden `main()` uses a counting fake device allocator to prove there are no leaks (and one leak in `LeakyPair`), and checks the `Tile` constructors, initialisation order, the silent copy caused by a destructor, copy-and-swap, the five inheritance traps, `dynamic_cast`, the diamond and `<=>`. Run it with `g++ -std=c++23 -O2 06-cpp/03-classes-and-raii.cpp && ./a.out`.
//!
//! Predict before running:
//! 1. Add `~Plain() = default;` to `Plain`. Does `std::move` still move the `Counted` member, or copy it? (`= default` still counts as user-declared. Check your answer.)
//! 2. Remove `noexcept` from `DeviceBuffer`'s move constructor and put buffers in a `std::vector`. Does it compile? Why is that different from the copyable `Elem` in lab 02?
//! 3. Remove `if (this != &o)` and run `b = std::move(b);` under ASan.
//!
//! ## Recall
//! - Q:: When does the compiler NOT generate a move constructor? ;; A:: When the class has a user-declared copy constructor, copy assignment, move assignment or destructor.
//! - Q:: `struct S { std::vector<int> v; ~S() {} }; S b = std::move(a);` — move or copy? ;; A:: Copy: the user-declared destructor suppresses the implicit move constructor, and the copy constructor binds the rvalue.
//! - Q:: In what order are members initialised? ;; A:: In declaration order, regardless of the member-initialiser list order; destroyed in reverse.
//! - Q:: What happens if a constructor throws halfway? ;; A:: Already-constructed members and bases are destroyed in reverse order; the destructor of the object itself does not run.
//! - Q:: State the rule of 0. ;; A:: Hold resources only in RAII members and declare none of the special members; the generated ones are correct.
//! - Q:: Why does copy-and-swap take its parameter by value? ;; A:: The copy (or move) happens before the function body, so a throwing copy leaves *this untouched; the noexcept swap then commits, and self-assignment works.
//! - Q:: What happens when a constructor calls a virtual function? ;; A:: It dispatches to the version in the class being constructed, not to a more-derived override.
//! - Q:: `Base* b = new Derived; b->scale();` with `Base::scale(int x = 1)` and `Derived::scale(int x = 100)` returning x*2 — result? ;; A:: 2: Derived's body runs (dynamic dispatch) with Base's default argument (bound statically).
//! - Q:: Derived declares `f(double)`; Base has `f(int)`. What does `d.f(1)` call? ;; A:: Derived::f(double): the derived name hides all base overloads named f. Fix with `using Base::f;`.
//! - Q:: What is object slicing? ;; A:: Copying a derived object into a base object by value keeps only the base part; derived data and dynamic type are lost.
//! - Q:: In a diamond with virtual inheritance, who constructs the shared base? ;; A:: The most-derived class; the intermediate classes' initialisers for it are ignored.
//! - Q:: What does dynamic_cast return on failure? ;; A:: nullptr for pointers; throws std::bad_cast for references. It needs a polymorphic type and RTTI.
//! - Q:: What does `auto operator<=>(const T&) const = default;` give you? ;; A:: Memberwise three-way comparison in declaration order, plus a defaulted operator==, so all six comparison operators work.
//! - Q:: Two options for a base class destructor? ;; A:: Public and virtual (deleted polymorphically) or protected and non-virtual (never deleted through the base).
//!
//! ## You can now…
//! - [ ] Write a move-only RAII wrapper with correct, noexcept moves and a safe empty state
//! - [ ] State which special members the compiler generates for any combination of user declarations
//! - [ ] Apply the rule of 0/3/5 and write copy-and-swap
//! - [ ] Explain initialisation order and constructor failure
//! - [ ] Overload operators idiomatically and use defaulted `<=>`
//! - [ ] Explain virtual dispatch, override/final, the five inheritance traps and the virtual destructor rule
//! - [ ] Explain the diamond, virtual inheritance and dynamic_cast's cost
//!
//! ## References
//! - B. Stroustrup, *A Tour of C++* (3rd ed.), chapters 5–6 (classes, essential operations)
//! - C++ Core Guidelines: C.20–C.22 (rule of zero/five), C.35 (base destructors), C.82 (no virtual calls in constructors)
//! - H. Hinnant, "Everything You Ever Wanted to Know About Move Semantics" (special-member table), ACCU 2014
