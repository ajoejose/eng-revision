// Lab for 06-cpp/01-language-core.md
// Type deduction, initialisation, lifetime extension, conversions, ADL.
#include <bit>
#include <cstdint>
#include <map>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

#include "lab.hpp"

// ---- lifetime tracing -------------------------------------------------------
struct Tracer {
  static inline int alive = 0;
  int v;
  explicit Tracer(int x) : v(x) { ++alive; }
  Tracer(const Tracer& o) : v(o.v) { ++alive; }
  ~Tracer() { --alive; }
};
Tracer make(int x) { return Tracer{x}; }

// A reference member bound to a temporary in a constructor does NOT extend it.
struct Holder {
  const Tracer& ref;
};

// ---- static local initialisation -------------------------------------------
int counter_calls = 0;
int& counter() {
  static int c = (++counter_calls, 100);  // runs once, thread-safely (C++11)
  return c;
}

// ---- ADL --------------------------------------------------------------------
namespace geo {
struct Vec { int x, y; };
int describe(const Vec& v) { return v.x * 10 + v.y; }  // found by ADL
}  // namespace geo

// ---- overload resolution ----------------------------------------------------
const char* pick(int) { return "int"; }
const char* pick(long) { return "long"; }
const char* pick(double) { return "double"; }
const char* pick(const char*) { return "const char*"; }
const char* pick(std::string) { return "std::string"; }

int main() {
  lab::section("auto and decltype deduction");
  const int ci = 1;
  int x = 2;
  int& rx = x;
  auto a1 = ci;          // int: top-level const dropped
  auto a2 = rx;          // int: reference dropped
  auto& a3 = ci;         // const int&: const kept under &
  auto&& a4 = x;         // int&: forwarding reference binds lvalue
  auto&& a5 = 42;        // int&&
  decltype(auto) a6 = rx;  // int&: exactly the expression's type
  CHECK((std::is_same_v<decltype(a1), int>));
  CHECK((std::is_same_v<decltype(a2), int>));
  CHECK((std::is_same_v<decltype(a3), const int&>));
  CHECK((std::is_same_v<decltype(a4), int&>));
  CHECK((std::is_same_v<decltype(a5), int&&>));
  CHECK((std::is_same_v<decltype(a6), int&>));
  CHECK((std::is_same_v<decltype(x), int>));     // name → declared type
  CHECK((std::is_same_v<decltype((x)), int&>));  // parenthesised lvalue → T&
  auto il = {1};
  CHECK((std::is_same_v<decltype(il), std::initializer_list<int>>));

  lab::section("braces vs parentheses");
  std::vector<int> p(3, 1);  // three ones
  std::vector<int> b{3, 1};  // the two values 3 and 1 (initializer_list wins)
  CHECK(p.size() == 3 && b.size() == 2);
  int zero{};                // value-initialised to 0
  CHECK(zero == 0);

  lab::section("lifetime extension");
  {
    const Tracer& r = make(7);  // temporary lives as long as r
    CHECK(Tracer::alive == 1 && r.v == 7);
  }
  CHECK(Tracer::alive == 0);
  {
    Holder h{make(8)};  // aggregate init: extension DOES apply here...
    CHECK(Tracer::alive == 1);
    (void)h;
  }
  CHECK(Tracer::alive == 0);
  // ...but binding a reference member to a temporary in a constructor's
  // mem-initialiser list is ill-formed (CWG 1696), and returning const T& to a
  // local always dangles.

  lab::section("integer conversions");
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wsign-compare"
  CHECK(!(-1 < 1u));               // -1 converts to UINT_MAX: the classic trap
#pragma GCC diagnostic pop
  CHECK(std::cmp_less(-1, 1u));    // C++20 safe comparison
  std::uint8_t u1 = 200, u2 = 100;
  auto sum = u1 + u2;              // integer promotion: both become int
  CHECK((std::is_same_v<decltype(sum), int>) && sum == 300);
  std::uint8_t wrapped = static_cast<std::uint8_t>(u1 + u2);
  CHECK(wrapped == 44);            // 300 mod 256
  CHECK(7 / -2 == -3 && 7 % -2 == 1);  // division truncates toward zero

  lab::section("casts");
  double d = 3.9;
  CHECK(static_cast<int>(d) == 3);
  const int locked = 5;
  const int* pc = &locked;
  int* pm = const_cast<int*>(pc);  // legal cast; WRITING through pm would be UB
  CHECK(*pm == 5);
  float f = 1.0f;
  CHECK(std::bit_cast<std::uint32_t>(f) == 0x3F800000u);  // defined type punning

  lab::section("static locals and ADL");
  counter(); counter(); ++counter();
  CHECK(counter_calls == 1 && counter() == 101);
  geo::Vec v{1, 2};
  CHECK(describe(v) == 12);  // no geo:: needed: argument's namespace is searched

  lab::section("overload resolution");
  CHECK(std::string(pick(1)) == "int");
  CHECK(std::string(pick(1L)) == "long");
  CHECK(std::string(pick(1.0f)) == "double");   // promotion float→double
  CHECK(std::string(pick("hi")) == "const char*");  // array-to-pointer beats user conversion
  CHECK(std::string(pick(std::string("hi"))) == "std::string");

  lab::section("structured bindings");
  std::map<std::string, int> m{{"a", 1}, {"b", 2}};
  int total = 0;
  for (const auto& [k, val] : m) total += val + static_cast<int>(k.size());
  CHECK(total == 5);

  return lab::finish();
}
