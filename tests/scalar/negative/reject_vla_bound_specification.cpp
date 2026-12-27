// expect: rejected cerastes-unsupported_declaration @ L10
// expect: rejected cerastes-unsupported_declaration @ L23
// twin: tests/scalar/array_bound_constant_unevaluated.cpp
// Pins: record 0020, question 1607: the bound is refused in a specification function's body and in a `CERASTES_CHECK` too, which no compiler evaluates
#include <cerastes.h>

CERASTES_PURE int width(int n)
    CERASTES_REQUIRES(0 <= n && n < 10)
{
  return (int)sizeof(((int (*)[n + 1])0)[0][0]);  // <- here
}

int f(int n)
    CERASTES_REQUIRES(0 <= n && n < 10)
    CERASTES_ENSURES(r, r == width(n))
{
  return 4;
}

int g(int n)
    CERASTES_REQUIRES(n == 1)
{
  CERASTES_CHECK(sizeof(((int (*)[n + 1])0)[0][0]) > 0);  // <- here
  return n;
}
