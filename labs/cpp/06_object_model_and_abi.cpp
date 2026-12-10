// Lab for 06-cpp/06-object-model-and-abi.md
// Layout, padding, EBO, vptrs, multiple inheritance, mangling (Itanium ABI, x86-64 / AArch64 Linux).
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <cxxabi.h>
#include <memory>
#include <new>
#include <string>
#include <type_traits>
#include <typeinfo>

#include "lab.hpp"

struct Bad  { char a; double b; char c; int d; };   // 1+7pad, 8, 1+3pad, 4 → 24
struct Good { double b; int d; char a; char c; };   // 8, 4, 1, 1, +2 pad → 16

struct Empty {};
struct WithEmptyMember { Empty e; int x; };                         // e takes a byte (+3 pad)
struct WithNoUnique { [[no_unique_address]] Empty e; int x; };      // e takes no space
struct EboDerived : Empty { int x; };                               // empty base: no space

struct Poly { virtual ~Poly() = default; int x; };                  // vptr + int + pad
struct A { virtual ~A() = default; int a = 1; };
struct B { virtual ~B() = default; int b = 2; };
struct AB : A, B { int c = 3; };                                    // two vptrs
struct VBase { int v; };
struct VDer : virtual VBase { int d; };

struct alignas(64) PaddedCounter { std::uint64_t n; };              // one per cache line

struct Flags { std::uint32_t valid : 1, dirty : 1, kind : 6, len : 24; };

struct alignas(16) TileDesc {   // host↔device descriptor
  std::uint64_t addr;
  std::uint32_t rows, cols;
  std::uint32_t ld;
  std::uint32_t flags;
};

struct NotTrivial { NotTrivial() {} int x; };
struct Trivial { Trivial() = default; int x; };

std::string demangle(const char* mangled) {
  int status = 0;
  std::unique_ptr<char, decltype(&std::free)> out(abi::__cxa_demangle(mangled, nullptr, nullptr, &status), &std::free);
  return status == 0 ? out.get() : mangled;
}
namespace foo { int bar(int x) { return x; } }

int main() {
  lab::section("padding and member order");
  std::printf("  sizeof(Bad)=%zu sizeof(Good)=%zu, offsetof(Bad,b)=%zu offsetof(Bad,d)=%zu\n",
              sizeof(Bad), sizeof(Good), offsetof(Bad, b), offsetof(Bad, d));
  CHECK(sizeof(Bad) == 24 && sizeof(Good) == 16);
  CHECK(alignof(Bad) == alignof(double));
  CHECK(sizeof(Flags) == 4);

  lab::section("empty types");
  CHECK(sizeof(Empty) == 1);                         // distinct objects need distinct addresses
  CHECK(sizeof(WithEmptyMember) == 8);
  CHECK(sizeof(WithNoUnique) == sizeof(int));
  CHECK(sizeof(EboDerived) == sizeof(int));

  lab::section("vptrs and multiple inheritance");
  std::printf("  sizeof(Poly)=%zu sizeof(AB)=%zu sizeof(VDer)=%zu\n", sizeof(Poly), sizeof(AB), sizeof(VDer));
  CHECK(sizeof(Poly) == 16);                          // 8 vptr + 4 int + 4 pad
  CHECK(sizeof(AB) == 32);                            // [vptrA a pad][vptrB b c]: c reuses B's tail padding
  AB ab;
  A* pa = &ab;
  B* pb = &ab;                                        // implicit this-adjustment
  auto addr = [](const void* p) { return reinterpret_cast<std::uintptr_t>(p); };
  std::printf("  &ab=%#lx  (A*)=%#lx  (B*)=%#lx\n", (unsigned long)addr(&ab), (unsigned long)addr(pa), (unsigned long)addr(pb));
  CHECK(addr(pa) == addr(&ab));
  CHECK(addr(pb) == addr(&ab) + 16);                  // B subobject lives after A's
  CHECK(static_cast<AB*>(pb) == &ab);                 // downcast adjusts back
  CHECK(dynamic_cast<void*>(pb) == static_cast<void*>(&ab));  // most-derived address

  lab::section("pointer-to-member sizes (Itanium)");
  CHECK(sizeof(int AB::*) == sizeof(std::ptrdiff_t));          // data member: an offset
  CHECK(sizeof(void (A::*)()) == 2 * sizeof(void*));           // function: ptr/vtable-offset + this-adjust

  lab::section("type properties that matter for memcpy and DMA");
  CHECK(std::is_standard_layout_v<TileDesc> && std::is_trivially_copyable_v<TileDesc>);
  CHECK(sizeof(TileDesc) == 32 && alignof(TileDesc) == 16);
  CHECK(!std::is_standard_layout_v<AB>);
  CHECK(std::is_trivially_default_constructible_v<Trivial>);
  CHECK(!std::is_trivially_default_constructible_v<NotTrivial>);
  CHECK(std::is_aggregate_v<Good> && !std::is_aggregate_v<Poly>);
  TileDesc src{0x1000, 64, 64, 64, 1}, dst{};
  std::memcpy(&dst, &src, sizeof dst);                // fine: trivially copyable
  CHECK(dst.cols == 64);

  lab::section("cache-line alignment");
  PaddedCounter counters[4];
  CHECK(sizeof(PaddedCounter) == 64);
  CHECK(addr(&counters[1]) - addr(&counters[0]) == 64);
  auto* heap = new PaddedCounter{};                   // C++17 aligned new honours alignas(64)
  CHECK(addr(heap) % 64 == 0);
  delete heap;

  lab::section("name mangling");
  CHECK(demangle("_ZN3foo3barEi") == "foo::bar(int)");
  CHECK(demangle("_Z3maxIiET_S0_S0_") == "int max<int>(int, int)");
  std::printf("  typeid(AB).name() = %s → %s\n", typeid(AB).name(), demangle(typeid(AB).name()).c_str());
  CHECK(demangle(typeid(AB).name()) == "AB");
  (void)foo::bar(1);

  return lab::finish();
}
