// expect: rejected cerastes-unsupported_expression @ L15
// twin: tests/scalar/array_bound_constant_unevaluated.cpp
// Pins: record 0020, question 1608: the program is wrong: the front end folds the bound and keeps nothing of it, g++ 16 gives up on the loop at compile time and runs the lambda in the program (`main` returns 1: `G` is changed and the contract of `f` is broken); clang 21 returns 0
#include <cerastes.h>
#include <type_traits>

int G = 1;

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  // the loop is over g++'s limit of 262144 iterations in a constant expression
  // and under the front end's own
  (void)sizeof(((int (*)[([](int& g) { if (!std::is_constant_evaluated()) g++; for (int i = 0; i < 300000; ++i) {} return 3; })(n)])0)[0][0]);  // <- here
  return n;
}

int main() { return f(1) == 1 && G == 1 ? 0 : 1; }
