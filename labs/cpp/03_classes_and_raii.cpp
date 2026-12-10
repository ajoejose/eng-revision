// Lab for 06-cpp/03-classes-and-raii.md
// RAII wrappers, special members, init order, virtual dispatch, inheritance.
#include <compare>
#include <cstdlib>
#include <memory>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

#include "lab.hpp"

// ---- a fake device allocator so leaks are countable --------------------------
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

// Rule of 5: owns one device allocation, move-only.
class DeviceBuffer {
 public:
  DeviceBuffer() = default;
  explicit DeviceBuffer(std::size_t bytes) : ptr_(dev::alloc(bytes)), size_(bytes) {}
  ~DeviceBuffer() { reset(); }
  DeviceBuffer(const DeviceBuffer&) = delete;
  DeviceBuffer& operator=(const DeviceBuffer&) = delete;
  DeviceBuffer(DeviceBuffer&& o) noexcept
      : ptr_(std::exchange(o.ptr_, nullptr)), size_(std::exchange(o.size_, 0)) {}
  DeviceBuffer& operator=(DeviceBuffer&& o) noexcept {
    if (this != &o) {
      reset();
      ptr_ = std::exchange(o.ptr_, nullptr);
      size_ = std::exchange(o.size_, 0);
    }
    return *this;
  }
  void* get() const noexcept { return ptr_; }
  std::size_t size() const noexcept { return size_; }
  explicit operator bool() const noexcept { return ptr_ != nullptr; }

 private:
  void reset() noexcept { if (ptr_) { dev::free(ptr_); ptr_ = nullptr; size_ = 0; } }
  void* ptr_ = nullptr;
  std::size_t size_ = 0;
};

// Rule of 0: members do all the work.
struct GemmBuffers {
  DeviceBuffer a, b, c;
  GemmBuffers(std::size_t n) : a(n), b(n), c(n) {}  // if c's alloc throws, a and b are freed
};

// Two raw resources in one class: leaks the first if the second throws.
struct LeakyPair {
  void* p1; void* p2;
  LeakyPair() : p1(dev::alloc(8)), p2(dev::alloc(8)) {}
  ~LeakyPair() { dev::free(p1); dev::free(p2); }
};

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

// ---- copy-and-swap ---------------------------------------------------------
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

// ---- virtual dispatch --------------------------------------------------------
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

// ---- diamond with virtual inheritance --------------------------------------
struct Device { int id; explicit Device(int i) : id(i) {} virtual ~Device() = default; };
struct Readable : virtual Device { Readable() : Device(1) {} };
struct Writable : virtual Device { Writable() : Device(2) {} };
struct ReadWrite : Readable, Writable { ReadWrite() : Device(3) {} };  // most-derived builds Device

// ---- defaulted comparisons (C++20) ------------------------------------------
struct TileId {
  int row, col;
  auto operator<=>(const TileId&) const = default;  // also gives ==
};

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
