// Lab for 06-cpp/08-templates-and-generic-code.md
// Deduction, specialisation, SFINAE vs if constexpr vs concepts, variadics, CRTP,
// two-phase lookup, CTAD, NTTPs, a templated micro-kernel.
#include <array>
#include <concepts>
#include <cstddef>
#include <list>
#include <string>
#include <type_traits>
#include <vector>

#include "lab.hpp"

// ---- deduction and specialisation ---------------------------------------
template <class T> const char* kind(T) { return "generic"; }
template <class T> const char* kind(T*) { return "pointer overload"; }   // more specialised
template <> const char* kind<int>(int) { return "int specialisation"; }

template <class T> struct is_ptr : std::false_type {};
template <class T> struct is_ptr<T*> : std::true_type {};                // partial specialisation
template <class T> struct is_ptr<T* const> : std::true_type {};

// ---- three generations of "only for integers" -----------------------------
template <class T, std::enable_if_t<std::is_integral_v<T>, int> = 0>
const char* describe_sfinae(T) { return "integral"; }
template <class T, std::enable_if_t<std::is_floating_point_v<T>, int> = 0>
const char* describe_sfinae(T) { return "floating"; }

template <class T> const char* describe_ifc(T) {
  if constexpr (std::is_integral_v<T>) return "integral";
  else if constexpr (std::is_floating_point_v<T>) return "floating";
  else return "other";
}

const char* describe_concept(std::integral auto) { return "integral"; }
const char* describe_concept(std::floating_point auto) { return "floating"; }

// ---- custom concepts and subsumption ------------------------------------------
template <class C>
concept Sized = requires(const C& c) {
  { c.size() } -> std::convertible_to<std::size_t>;
};
template <class T> concept Number = std::integral<T> || std::floating_point<T>;

template <std::integral T> const char* rank(T) { return "integral"; }
template <std::signed_integral T> const char* rank(T) { return "signed_integral"; }  // subsumes

template <Sized C> std::size_t count(const C& c) { return c.size(); }

// ---- variadics --------------------------------------------------------------
template <class... Ts> auto sum(Ts... xs) { return (xs + ... + 0); }        // fold
template <class... Ts> constexpr std::size_t count_args(Ts&&...) { return sizeof...(Ts); }
template <class... Ts> bool all_positive(Ts... xs) { return ((xs > 0) && ...); }

// ---- CRTP -------------------------------------------------------------------
template <class Derived>
struct KernelBase {
  int launches = 0;
  int run(int x) { ++launches; return static_cast<Derived&>(*this).compute(x); }  // no virtual
};
struct Doubler : KernelBase<Doubler> { int compute(int x) { return 2 * x; } };
struct Squarer : KernelBase<Squarer> { int compute(int x) { return x * x; } };
template <class K> int run_twice(KernelBase<K>& k, int x) { return k.run(k.run(x)); }

// ---- two-phase lookup ---------------------------------------------------------
template <class T> struct Base { int base_value = 10; using value_type = T; };
template <class T> struct Child : Base<T> {
  int get() { return this->base_value; }          // plain base_value: "not declared"
  typename Base<T>::value_type make() { return {}; }  // typename: dependent type name
};

// ---- template template parameter, CTAD, NTTPs --------------------------------
template <template <class...> class Container> struct Holder { Container<int> c{1, 2, 3}; };

template <class T> struct Pair { T a, b; };
template <class T> Pair(T, T) -> Pair<T>;          // deduction guide (implicit for aggregates in C++20)

template <std::size_t N> struct FixedString {      // class-type NTTP (C++20)
  char s[N]{};
  constexpr FixedString(const char (&in)[N]) { for (std::size_t i = 0; i < N; ++i) s[i] = in[i]; }
};
template <FixedString Name> constexpr std::size_t name_len() { return sizeof(Name.s) - 1; }

// ---- a micro-kernel templated on tile sizes --------------------------------------
template <int TM, int TN, int TK>
void micro_gemm(const float* A, const float* B, float* C, int lda, int ldb, int ldc) {
  static_assert(TM * TN <= 64, "accumulator tile must fit in registers");
  float acc[TM][TN] = {};                         // sizes known → fully unrolled, kept in registers
  for (int k = 0; k < TK; ++k)
    for (int i = 0; i < TM; ++i)
      for (int j = 0; j < TN; ++j) acc[i][j] += A[i * lda + k] * B[k * ldb + j];
  for (int i = 0; i < TM; ++i)
    for (int j = 0; j < TN; ++j) C[i * ldc + j] += acc[i][j];
}

int main() {
  lab::section("deduction, overloading, specialisation");
  int i = 0;
  CHECK(std::string(kind(1.0)) == "generic");
  CHECK(std::string(kind(&i)) == "pointer overload");
  CHECK(std::string(kind(1)) == "int specialisation");
  CHECK(is_ptr<int*>::value && is_ptr<int* const>::value && !is_ptr<int>::value);

  lab::section("SFINAE, if constexpr, concepts agree");
  CHECK(std::string(describe_sfinae(1)) == "integral" && std::string(describe_sfinae(1.0)) == "floating");
  CHECK(std::string(describe_ifc(1)) == "integral" && std::string(describe_ifc("x")) == "other");
  CHECK(std::string(describe_concept(1u)) == "integral" && std::string(describe_concept(1.0f)) == "floating");

  lab::section("concepts: requires-expressions and subsumption");
  CHECK(Sized<std::vector<int>> && Sized<std::string> && !Sized<int>);
  CHECK(Number<float> && !Number<std::string>);
  CHECK(count(std::list<int>{1, 2, 3}) == 3);
  CHECK(std::string(rank(1)) == "signed_integral");   // more constrained wins
  CHECK(std::string(rank(1u)) == "integral");

  lab::section("variadic templates and folds");
  CHECK(sum(1, 2, 3, 4) == 10 && sum() == 0);
  CHECK(count_args(1, "a", 2.0) == 3);
  CHECK(all_positive(1, 2, 3) && !all_positive(1, -2));

  lab::section("CRTP: static polymorphism");
  Doubler d; Squarer s;
  CHECK(run_twice(d, 3) == 12 && run_twice(s, 3) == 81);
  CHECK(d.launches == 2 && sizeof(Doubler) == sizeof(int));  // no vptr

  lab::section("two-phase lookup");
  Child<float> c;
  CHECK(c.get() == 10);
  CHECK((std::is_same_v<decltype(c.make()), float>));

  lab::section("template template params, CTAD, class NTTPs");
  Holder<std::vector> hv; Holder<std::list> hl;
  CHECK(hv.c.size() == 3 && hl.c.size() == 3);
  Pair p{1.5, 2.5};
  CHECK((std::is_same_v<decltype(p), Pair<double>>));
  std::vector v{1, 2, 3};                        // CTAD: vector<int>
  CHECK((std::is_same_v<decltype(v), std::vector<int>>));
  static_assert(name_len<"gemm">() == 4);
  CHECK(true);

  lab::section("templated micro-kernel");
  std::array<float, 4 * 8> A{}, B{};
  std::array<float, 4 * 4> C{};
  for (int r = 0; r < 4; ++r) for (int k = 0; k < 8; ++k) A[r * 8 + k] = 1.0f;
  for (int k = 0; k < 8; ++k) for (int col = 0; col < 4; ++col) B[k * 4 + col] = static_cast<float>(col);
  micro_gemm<4, 4, 8>(A.data(), B.data(), C.data(), 8, 4, 4);
  CHECK(C[0] == 0.0f && C[3] == 24.0f && C[15] == 24.0f);

  return lab::finish();
}
