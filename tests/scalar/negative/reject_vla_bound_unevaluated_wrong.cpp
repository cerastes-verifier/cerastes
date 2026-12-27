// expect: rejected cerastes-unsupported_declaration @ L11
// twin: tests/scalar/array_bound_constant_unevaluated.cpp
// Pins: record 0020, question 1607: the program is wrong where the bound is evaluated (g++ 16 evaluates `n++` at -O0 and -O2, `f(1)` returns 2; clang 21 returns 1), and the front end keeps no statement for the bound, only the function scope's dimension
#include <cerastes.h>

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  [[maybe_unused]] int x = (int)sizeof(((int (*)  // the bound stands on the next line
      [n++])0)[0][0]);  // <- here
  return n;
}
