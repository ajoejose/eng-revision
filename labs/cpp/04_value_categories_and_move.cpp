// Lab for 06-cpp/04-value-categories-and-move.md
// Value categories, std::move/forward, reference collapsing, copy elision.
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

#include "lab.hpp"

// decltype((e)) encodes the value category: T& → lvalue, T&& → xvalue, T → prvalue.
template <class T> constexpr const char* category = "prvalue";
template <class T> constexpr const char* category<T&> = "lvalue";
template <class T> constexpr const char* category<T&&> = "xvalue";
#define CATEGORY(...) std::string(category<decltype((__VA_ARGS__))>)

struct Counter {
  static inline int copies = 0, moves = 0;
  static void reset() { copies = moves = 0; }
  int v = 0;
  Counter() = default;
  explicit Counter(int x) : v(x) {}
  Counter(const Counter& o) : v(o.v) { ++copies; }
  Counter(Counter&& o) noexcept : v(std::exchange(o.v, -1)) { ++moves; }
  Counter& operator=(const Counter& o) { v = o.v; ++copies; return *this; }
  Counter& operator=(Counter&& o) noexcept { v = std::exchange(o.v, -1); ++moves; return *this; }
};

// ---- forwarding -------------------------------------------------------------
struct Sink { Counter c; explicit Sink(const Counter& x) : c(x) {} explicit Sink(Counter&& x) : c(std::move(x)) {} };
template <class T> Sink make_forward(T&& arg) { return Sink(std::forward<T>(arg)); }
template <class T> Sink make_noforward(T&& arg) { return Sink(arg); }  // arg is an lvalue!

Counter g_store;
void take_rref(Counter&& c) { g_store = c; }             // c is a named lvalue → copy
void take_rref_moved(Counter&& c) { g_store = std::move(c); }

// ---- copy elision -----------------------------------------------------------
struct Pinned {  // neither copyable nor movable
  int v;
  explicit Pinned(int x) : v(x) {}
  Pinned(const Pinned&) = delete;
  Pinned(Pinned&&) = delete;
};
Pinned make_pinned() { return Pinned(42); }  // OK since C++17: guaranteed elision

Counter nrvo() { Counter c(1); return c; }  // NRVO: usually zero moves
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wpessimizing-move"
Counter pessimised() { Counter c(1); return std::move(c); }  // blocks NRVO: one move
#pragma GCC diagnostic pop
Counter from_param(Counter c) { return c; }  // parameters can't be NRVO'd: implicit move
Counter pick(bool b) { Counter x(1), y(2); return b ? x : y; }  // conditional: copies!

// ---- ref-qualified members --------------------------------------------------
struct Tile {
  std::vector<float> data = std::vector<float>(1024);
  const std::vector<float>& get() const& { return data; }
  std::vector<float> get() && { return std::move(data); }  // steal from a temporary
};

int main() {
  lab::section("value categories");
  int x = 0;
  int&& rr = 1;
  CHECK(CATEGORY(x) == "lvalue");
  CHECK(CATEGORY(42) == "prvalue");
  CHECK(CATEGORY(x + 1) == "prvalue");
  CHECK(CATEGORY(std::move(x)) == "xvalue");
  CHECK(CATEGORY(rr) == "lvalue");             // a named rvalue reference is an lvalue
  CHECK(CATEGORY(static_cast<int&&>(x)) == "xvalue");
  CHECK(CATEGORY(Counter{}.v) == "xvalue");    // member of an rvalue
  CHECK(CATEGORY("literal") == "lvalue");      // string literals are lvalues (arrays)
  CHECK(CATEGORY(++x) == "lvalue");
  CHECK(CATEGORY(x++) == "prvalue");

  lab::section("std::move is only a cast");
  Counter::reset();
  Counter a(5);
  auto&& r = std::move(a);  // nothing moved yet
  CHECK(Counter::moves == 0 && a.v == 5);
  Counter b = std::move(r);  // r is a named reference → lvalue → would copy...
  (void)b;                   // ...but std::move(r) makes it an xvalue → move
  CHECK(Counter::moves == 1 && a.v == -1);
  const Counter ca(7);
  Counter c = std::move(ca);  // const rvalue can't bind to Counter&& → copy
  (void)c;
  CHECK(Counter::copies == 1);

  lab::section("containers: copy, move, emplace");
  Counter::reset();
  std::vector<Counter> v;
  v.reserve(3);
  Counter t(3);
  v.push_back(t);             // copy
  v.push_back(std::move(t));  // move
  v.emplace_back(9);          // constructed in place: neither
  CHECK(Counter::copies == 1 && Counter::moves == 1);

  lab::section("named rvalue references are lvalues");
  Counter::reset();
  take_rref(Counter(1));
  CHECK(Counter::copies == 1 && Counter::moves == 0);
  Counter::reset();
  take_rref_moved(Counter(1));
  CHECK(Counter::copies == 0 && Counter::moves == 1);

  lab::section("perfect forwarding");
  Counter src(4);
  Counter::reset();
  make_forward(src);            // lvalue in → copy
  make_forward(Counter(4));     // rvalue in → move
  CHECK(Counter::copies == 1 && Counter::moves == 1);
  Counter::reset();
  make_noforward(Counter(4));   // forgot std::forward → copy
  CHECK(Counter::copies == 1 && Counter::moves == 0);

  lab::section("reference collapsing");
  using L = int&;
  using R = int&&;
  static_assert(std::is_same_v<L&, int&>);
  static_assert(std::is_same_v<L&&, int&>);
  static_assert(std::is_same_v<R&, int&>);
  static_assert(std::is_same_v<R&&, int&&>);
  CHECK(true);

  lab::section("copy elision and return");
  Pinned p = make_pinned();
  CHECK(p.v == 42);
  Counter::reset(); { Counter n = nrvo(); (void)n; }
  int nrvo_moves = Counter::moves;
  Counter::reset(); { Counter n = pessimised(); (void)n; }
  int pess_moves = Counter::moves;
  Counter::reset(); { Counter n = from_param(Counter(3)); (void)n; }
  int param_moves = Counter::moves;
  Counter::reset(); { Counter n = pick(true); (void)n; }
  int pick_copies = Counter::copies;
  std::printf("  return local: %d moves | return std::move(local): %d | return param: %d | ternary: %d copies\n",
              nrvo_moves, pess_moves, param_moves, pick_copies);
  CHECK(nrvo_moves == 0);   // GCC/Clang apply NRVO here (allowed, not required)
  CHECK(pess_moves == 1);
  CHECK(param_moves == 1);
  CHECK(pick_copies == 1);  // b ? x : y is an lvalue: no implicit move

  lab::section("ref-qualified getters");
  Tile tile;
  const auto& view = tile.get();       // lvalue: reference, no copy
  auto stolen = Tile{}.get();          // rvalue: moves the vector out
  CHECK(view.size() == 1024 && stolen.size() == 1024);

  lab::section("moved-from objects: valid, unspecified");
  std::string longs(100, 'x');
  std::string dst = std::move(longs);
  std::printf("  moved-from long string size: %zu (unspecified; libstdc++ leaves it empty)\n", longs.size());
  longs = "reuse is fine";  // assigning to a moved-from object is always OK
  CHECK(longs == "reuse is fine" && dst.size() == 100);

  return lab::finish();
}
