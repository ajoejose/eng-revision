// UB demo: reading an uninitialised variable (erroneous behaviour in C++26).
#include <cstdio>
__attribute__((noinline)) int pick(bool flag) {
  int r;                      // no initialiser
  if (flag) r = 7;
  return r;                   // garbage (or anything) when flag is false
}
int main(int argc, char**) {
  std::printf("pick(false) = %d\n", pick(argc > 5));
}
