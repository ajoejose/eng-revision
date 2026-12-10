// UB demo: the optimiser assumes signed overflow never happens.
#include <climits>
#include <cstdio>
__attribute__((noinline)) int twice_then_half(int x) { return (x * 2) / 2; }   // folded to x at -O2
__attribute__((noinline)) bool plus_one_is_bigger(int x) { return x + 1 > x; } // folded to true
int main(int argc, char**) {
  volatile int big = INT_MAX - (argc - 1);   // INT_MAX, but the compiler can't see it
  std::printf("twice_then_half(INT_MAX) = %d, plus_one_is_bigger(INT_MAX) = %d\n",
              twice_then_half(big), plus_one_is_bigger(big));
}
