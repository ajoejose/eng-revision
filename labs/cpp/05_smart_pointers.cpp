// Lab for 06-cpp/05-smart-pointers-and-ownership.md
// unique_ptr size and deleters, shared_ptr control blocks, make_shared,
// weak_ptr and cycles, enable_shared_from_this, the aliasing constructor.
#include <atomic>
#include <cstdio>
#include <cstdlib>
#include <memory>
#include <new>
#include <string>
#include <thread>
#include <utility>
#include <vector>

#include "lab.hpp"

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

// ---- cycles ---------------------------------------------------------------
struct Node {
  static inline int alive = 0;
  std::shared_ptr<Node> next;  // owning
  std::weak_ptr<Node> prev;    // non-owning back edge breaks the cycle
  Node() { ++alive; }
  ~Node() { --alive; }
};
struct BadNode {
  static inline int alive = 0;
  std::shared_ptr<BadNode> other;
  BadNode() { ++alive; }
  ~BadNode() { --alive; }
};

// ---- enable_shared_from_this --------------------------------------------------
struct Session : std::enable_shared_from_this<Session> {
  std::vector<std::shared_ptr<Session>>* registry;
  explicit Session(std::vector<std::shared_ptr<Session>>* r) : registry(r) {}
  void start() { registry->push_back(shared_from_this()); }  // not shared_ptr(this)!
};

// ---- polymorphic deletion without a virtual destructor -----------------------
struct NoVirtualBase { ~NoVirtualBase() {} };
struct DerivedOwner : NoVirtualBase {
  static inline int destroyed = 0;
  ~DerivedOwner() { ++destroyed; }
};


// ---- interview classics: minimal unique_ptr and shared_ptr ---------------------------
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

int main() {
  lab::section("unique_ptr is free");
  auto lambda_del = [](c_handle* h) { c_close(h); };
  CHECK(sizeof(std::unique_ptr<int>) == sizeof(int*));
  CHECK(sizeof(std::unique_ptr<c_handle, decltype(lambda_del)>) == sizeof(void*));  // empty deleter: EBO
  CHECK(sizeof(std::unique_ptr<c_handle, void (*)(c_handle*)>) == 2 * sizeof(void*));
  {
    std::unique_ptr<c_handle, decltype(&c_close)> h(c_open(3), &c_close);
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
  if (auto locked = w.lock()) CHECK(locked->v == 7);
  a.reset();
  CHECK(Widget::alive == 0 && w.expired() && !w.lock());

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
  struct Model { std::vector<float> weights = std::vector<float>(8, 1.0f); };
  std::shared_ptr<std::vector<float>> wview;
  {
    auto model = std::make_shared<Model>();
    wview = std::shared_ptr<std::vector<float>>(model, &model->weights);  // shares model's count
  }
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
