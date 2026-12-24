// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: `CERASTES_PURE` and `CERASTES_PREDICATE` functions, which are written with `inline`, beside a `static` local: a specification function is not refused for it
// Written for record 0076 item 8 (questions 834, 835) before the code stood (test-mutator-c)
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE int twice(int x)
    CERASTES_REQUIRES(0 <= x && x < 100)
    CERASTES_ENSURES(r, r == x + x)
{
  return x + x;
}

CERASTES_PREDICATE bool cell(int* p)
{
  return cerastes_owns(*p);
}

int count(void)
    CERASTES_ENSURES(r, r == 3)
{
  static int s;
  s = 3;
  CERASTES_CHECK(twice(2) == 4);
  CERASTES_CHECK(s == 3);
  return s;
}
