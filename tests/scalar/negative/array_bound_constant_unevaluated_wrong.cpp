// expect: error check @ L11
// twin: tests/scalar/array_bound_constant_unevaluated.cpp
// Pins: record 0020, question 1607: the twin: the bound of a row type gives the size of the element, not of the row
#include <cerastes.h>

int shapes(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  [[maybe_unused]] int x = (int)sizeof(((int (*)[3])0)[0][0]);
  CERASTES_CHECK(x == 12);  // <- here
  return n;
}
