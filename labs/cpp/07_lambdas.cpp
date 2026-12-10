// Lab for 06-cpp/07-lambdas.md
// Closures, captures, mutable, init-capture, generic lambdas, std::function cost.
#include <algorithm>
#include <array>
#include <cstdlib>
#include <functional>
#include <memory>
#include <new>
#include <numeric>
#include <string>
#include <type_traits>
#include <vector>

#include "lab.hpp"

static int g_news = 0;
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wmismatched-new-delete"
void* operator new(std::size_t n) { ++g_news; if (void* p = std::malloc(n ? n : 1)) return p; throw std::bad_alloc(); }
void operator delete(void* p) noexcept { std::free(p); }
void operator delete(void* p, std::size_t) noexcept { std::free(p); }
#pragma GCC diagnostic pop

// What the compiler writes for [k, &sum](int x) { sum += x * k; }
struct HandWritten {
  int k;
  int& sum;
  void operator()(int x) const { sum += x * k; }
};

struct Widget {
  int v = 1;
  auto by_this() { return [this] { return v; }; }      // captures the pointer
  auto by_copy() { return [*this] { return v; }; }     // C++17: captures a copy of *this
};

int apply(int (*fp)(int), int x) { return fp(x); }      // C-style callback API

int main() {
  lab::section("a lambda is a class");
  int k = 3, sum = 0;
  auto f = [k, &sum](int x) { sum += x * k; };
  HandWritten h{k, sum};
  f(2); h(2);
  CHECK(sum == 12);
  CHECK(sizeof(f) == sizeof(HandWritten));             // an int and a reference (pointer)
  auto empty = [] {};
  CHECK(sizeof(empty) == 1 && std::is_empty_v<decltype(empty)>);
  auto f2 = [k, &sum](int x) { sum += x * k; };
  CHECK(!(std::is_same_v<decltype(f), decltype(f2)>)); // every lambda has a unique type

  lab::section("value captures are snapshots");
  int n = 1;
  auto by_val = [n] { return n; };
  auto by_ref = [&n] { return n; };
  n = 42;
  CHECK(by_val() == 1 && by_ref() == 42);

  lab::section("mutable changes the copy, not the original");
  int calls = 0;
  auto counter = [calls]() mutable { return ++calls; };
  counter(); counter();
  CHECK(counter() == 3 && calls == 0);
  auto copy = counter;                                  // copies the closure's state too
  CHECK(copy() == 4 && counter() == 4);

  lab::section("init-capture moves a unique_ptr in");
  auto p = std::make_unique<int>(7);
  auto owns = [q = std::move(p)] { return *q; };
  CHECK(!p && owns() == 7);
  CHECK(!std::is_copy_constructible_v<decltype(owns)>);  // move-only closure

  lab::section("[this] vs [*this]");
  std::function<int()> live, snap;
  {
    Widget w;
    live = w.by_this();
    snap = w.by_copy();
    w.v = 5;
    CHECK(live() == 5 && snap() == 1);
  }
  CHECK(snap() == 1);  // still fine; calling live() now would read a dead object

  lab::section("generic and template lambdas");
  auto add = [](auto a, auto b) { return a + b; };
  CHECK(add(1, 2) == 3 && add(std::string("a"), std::string("b")) == "ab");
  auto first = []<class T>(const std::vector<T>& v) { return v.front(); };  // C++20
  CHECK(first(std::vector<double>{2.5, 1.0}) == 2.5);

  lab::section("captureless lambdas convert to function pointers");
  CHECK(apply([](int x) { return x * 2; }, 21) == 42);
  int (*fp)(int) = [](int x) { return x + 1; };
  CHECK(fp(1) == 2);

  lab::section("constexpr lambdas (C++17)");
  constexpr auto sq = [](int x) { return x * x; };
  static_assert(sq(8) == 64);
  CHECK(true);

  lab::section("recursion without std::function");
  auto fib = [](auto self, int i) -> int { return i < 2 ? i : self(self, i - 1) + self(self, i - 2); };
  CHECK(fib(fib, 20) == 6765);

  lab::section("immediately invoked lambda for const init");
  const std::vector<int> table = [] {
    std::vector<int> t(8);
    std::iota(t.begin(), t.end(), 0);
    return t;
  }();
  CHECK(table.back() == 7);

  lab::section("std::function: type erasure has a price");
  std::printf("  sizeof(std::function<int()>) = %zu\n", sizeof(std::function<int()>));
  int small = 1;
  int before = g_news;
  std::function<int()> fs = [small] { return small; };
  int small_allocs = g_news - before;
  std::array<int, 16> big{};
  big[0] = 9;
  before = g_news;
  std::function<int()> fb = [big] { return big[0]; };
  int big_allocs = g_news - before;
  std::printf("  small capture: %d allocations, 64-byte capture: %d\n", small_allocs, big_allocs);
  CHECK(small_allocs == 0 && big_allocs == 1);
  CHECK(fs() == 1 && fb() == 9);
  std::move_only_function<int()> mof = std::move(owns);  // C++23: holds move-only callables
  CHECK(mof() == 7);

  lab::section("lambdas with algorithms");
  std::vector<int> v{5, 3, 9, 1, 7};
  int comparisons = 0;
  std::sort(v.begin(), v.end(), [&comparisons](int a, int b) { ++comparisons; return a > b; });
  CHECK(std::is_sorted(v.begin(), v.end(), std::greater<>{}) && comparisons > 0);
  int threshold = 4;
  auto cnt = std::count_if(v.begin(), v.end(), [threshold](int x) { return x > threshold; });
  CHECK(cnt == 3);

  return lab::finish();
}
