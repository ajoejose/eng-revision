// UB demo: the optimiser assumes an int* and a float* never point to the same object.
#include <cstdio>
__attribute__((noinline)) int store_both(int* i, float* f) {
  *i = 1;
  *f = 2.0f;      // if f aliases i, this overwrites *i...
  return *i;      // ...but at -O2 the compiler returns the constant 1
}
int main() {
  int x = 0;
  std::printf("store_both(&x, (float*)&x) = %#x\n", store_both(&x, reinterpret_cast<float*>(&x)));
}
