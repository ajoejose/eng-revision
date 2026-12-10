// Lab for 06-cpp/15-idioms.md
// pimpl, type erasure with a small buffer, policy-based design, strong types, scope guards, passkey.
#include <cstdlib>
#include <cstring>
#include <memory>
#include <new>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

#include "lab.hpp"

static int g_news = 0;
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wmismatched-new-delete"
void* operator new(std::size_t n) { ++g_news; if (void* p = std::malloc(n ? n : 1)) return p; throw std::bad_alloc(); }
void operator delete(void* p) noexcept { std::free(p); }
void operator delete(void* p, std::size_t) noexcept { std::free(p); }
#pragma GCC diagnostic pop

// ===== pimpl ======================================================================
// --- what would be in runtime.h: no implementation types, stable layout ---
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
// --- what would be in runtime.cpp ---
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

// ===== type erasure with a small-buffer optimisation ===================================
// Any type with `double run(double) const` can be stored, by value, without a common base.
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
struct Scale { double a; double run(double x) const { return a * x; } };
struct Bias { double b; double run(double x) const { return x + b; } };
struct Lut { double table[16]; double run(double x) const { return table[static_cast<int>(x) & 15]; } };  // 128 B

// ===== policy-based design ===========================================================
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

// ===== strong types ===================================================================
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

// ===== scope guard ======================================================================
template <class F> class ScopeExit {
  F f_; bool active_ = true;
 public:
  explicit ScopeExit(F f) : f_(std::move(f)) {}
  ~ScopeExit() { if (active_) f_(); }
  void dismiss() { active_ = false; }
  ScopeExit(const ScopeExit&) = delete;
  ScopeExit& operator=(const ScopeExit&) = delete;
};

// ===== passkey ============================================================================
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

int main() {
  lab::section("pimpl");
  Runtime rt(3);
  rt.submit(10);
  Runtime moved = std::move(rt);
  CHECK(moved.submit(11) == 2 && moved.device() == 3);
  CHECK(sizeof(Runtime) == sizeof(void*));             // the header's layout never changes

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

  lab::section("passkey");
  Device dev;
  auto buf = dev.alloc(4096);
  CHECK(buf->bytes() == 4096);
  CHECK(!(std::is_default_constructible_v<Key>));       // outsiders can't make a Key

  return lab::finish();
}
