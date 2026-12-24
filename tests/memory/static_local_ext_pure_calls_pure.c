// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a `pure` function that calls a `pure` one, applied in an annotation or not, beside a `static` local
// Written for record 0076 item 8 (questions 834) before the code stood (test-mutator-c)
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE int one(void)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}

CERASTES_PURE int two(void)
{
  return one() + one();
}

CERASTES_PURE int unread(void)
{
  return two();
}

int count(void)
    CERASTES_ENSURES(r, r == 3)
{
  static int s;
  s = 3;
  CERASTES_CHECK(two() == 2);
  CERASTES_CHECK(s == 3);
  return s;
}
