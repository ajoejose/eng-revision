// Lab for 06-cpp/02-error-handling.md
// Unwinding, exception-safety guarantees, noexcept and vector, expected/optional.
#include <version>
#if defined(__cpp_lib_expected)
#include <expected>
#endif
#include <optional>
#include <stdexcept>
#include <string>
#include <system_error>
#include <thread>
#include <utility>
#include <vector>

#include "lab.hpp"

// ---- unwinding runs destructors ---------------------------------------------
std::vector<std::string> trace;
struct Guard {
  std::string name;
  explicit Guard(std::string n) : name(std::move(n)) { trace.push_back("+" + name); }
  ~Guard() { trace.push_back("-" + name); }
};
void inner() { Guard g("inner"); throw std::runtime_error("boom"); }
void outer() { Guard g("outer"); inner(); }

// ---- catching by value slices ----------------------------------------------
struct BaseErr : std::exception { const char* what() const noexcept override { return "base"; } };
struct DerivedErr : BaseErr { const char* what() const noexcept override { return "derived"; } };

// ---- strong guarantee with copy-and-swap ------------------------------------
struct Config {
  std::vector<int> values;
  std::string name;
  // Strong: build the new state on the side, then commit with nothrow swaps.
  void update(const std::vector<int>& v, const std::string& n, bool fail_midway) {
    Config tmp{values, name};
    tmp.values = v;
    if (fail_midway) throw std::runtime_error("validation failed");
    tmp.name = n;
    swap(tmp);  // noexcept commit
  }
  // Basic only: modifies in place, so a throw leaves a mixed (but valid) state.
  void update_basic(const std::vector<int>& v, const std::string& n, bool fail_midway) {
    values = v;
    if (fail_midway) throw std::runtime_error("validation failed");
    name = n;
  }
  void swap(Config& o) noexcept { values.swap(o.values); name.swap(o.name); }
};

// ---- noexcept move decides whether vector moves or copies --------------------
template <bool NoexceptMove>
struct Elem {
  static inline int copies = 0, moves = 0;
  std::vector<int> payload = std::vector<int>(4);
  Elem() = default;
  Elem(const Elem& o) : payload(o.payload) { ++copies; }
  Elem(Elem&& o) noexcept(NoexceptMove) : payload(std::move(o.payload)) { ++moves; }
};

// ---- expected / optional ----------------------------------------------------
#if defined(__cpp_lib_expected)   // Clang with libstdc++ 13 doesn't expose it
enum class Err { too_big, misaligned };
std::expected<int, Err> alloc(int bytes) {
  if (bytes > 1024) return std::unexpected(Err::too_big);
  if (bytes % 64) return std::unexpected(Err::misaligned);
  return bytes / 64;  // number of cache lines
}
std::expected<int, Err> to_tiles(int lines) { return lines / 2; }

#endif

std::optional<int> parse_digit(char c) {
  if (c < '0' || c > '9') return std::nullopt;
  return c - '0';
}

[[nodiscard]] std::error_code open_device(int id) {
  if (id < 0) return std::make_error_code(std::errc::no_such_device);
  return {};
}

int main() {
  lab::section("stack unwinding runs destructors in reverse");
  try { outer(); } catch (const std::exception& e) { trace.push_back(std::string("caught:") + e.what()); }
  CHECK((trace == std::vector<std::string>{"+outer", "+inner", "-inner", "-outer", "caught:boom"}));

  lab::section("catch by reference, not by value");
  std::string by_value, by_ref;
#pragma GCC diagnostic push
#if !defined(__clang__)
#pragma GCC diagnostic ignored "-Wcatch-value"
#endif
  try { throw DerivedErr{}; } catch (BaseErr e) { by_value = e.what(); }        // sliced copy
#pragma GCC diagnostic pop
  try { throw DerivedErr{}; } catch (const BaseErr& e) { by_ref = e.what(); }   // dynamic type kept
  CHECK(by_value == "base");
  CHECK(by_ref == "derived");

  lab::section("strong vs basic guarantee");
  Config c{{1, 2}, "old"};
  try { c.update({9, 9, 9}, "new", true); } catch (...) {}
  CHECK(c.values == (std::vector<int>{1, 2}) && c.name == "old");  // untouched
  try { c.update_basic({9, 9, 9}, "new", true); } catch (...) {}
  CHECK(c.values.size() == 3 && c.name == "old");  // half-updated: valid but mixed

  lab::section("vector growth: move_if_noexcept");
  {
    std::vector<Elem<true>> v;
    for (int i = 0; i < 17; ++i) v.emplace_back();
    std::printf("  noexcept move:   %d copies, %d moves\n", Elem<true>::copies, Elem<true>::moves);
    CHECK(Elem<true>::copies == 0 && Elem<true>::moves > 0);
  }
  {
    std::vector<Elem<false>> v;
    for (int i = 0; i < 17; ++i) v.emplace_back();
    std::printf("  throwing move:   %d copies, %d moves\n", Elem<false>::copies, Elem<false>::moves);
    CHECK(Elem<false>::copies > 0 && Elem<false>::moves == 0);
  }

#if defined(__cpp_lib_expected)
  lab::section("std::expected chains (C++23)");
  auto ok = alloc(512).and_then(to_tiles).transform([](int t) { return t * 10; });
  CHECK(ok.has_value() && *ok == 40);
  auto bad = alloc(100).and_then(to_tiles);
  CHECK(!bad && bad.error() == Err::misaligned);
  auto recovered = alloc(4096).or_else([](Err) { return std::expected<int, Err>(0); });
  CHECK(recovered.value() == 0);
  try { (void)alloc(4096).value(); } catch (const std::bad_expected_access<Err>& e) { CHECK(e.error() == Err::too_big); }

#else
  std::printf("\n  std::expected not available with this compiler/library: skipped\n");
#endif

  lab::section("std::optional");
  CHECK(parse_digit('7').value_or(-1) == 7);
  CHECK(parse_digit('x').value_or(-1) == -1);
  CHECK(parse_digit('4').transform([](int d) { return d * d; }) == 16);

  lab::section("error codes");
  auto ec = open_device(-1);
  CHECK(static_cast<bool>(ec) && ec == std::errc::no_such_device);
  CHECK(!open_device(0));

  lab::section("exceptions across threads: exception_ptr");
  std::exception_ptr eptr;
  std::thread t([&] {
    try { throw std::out_of_range("worker failed"); } catch (...) { eptr = std::current_exception(); }
  });
  t.join();
  std::string msg;
  try { if (eptr) std::rethrow_exception(eptr); } catch (const std::out_of_range& e) { msg = e.what(); }
  CHECK(msg == "worker failed");

  return lab::finish();
}
