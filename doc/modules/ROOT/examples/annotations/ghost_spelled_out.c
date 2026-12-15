// expect: verified
// expect: native-ok
// mode: c23, c++20
// A ghost statement as the macro writes it and as the raw attribute, which another compiler does not know and so stands under the guard.
// Derived from tests/annotations/ghost_int_earlier_value.c and negative/ghost_raw_check_wrong.c.
#include <cerastes.h>
#include <stddef.h>

int bump(int x)
    CERASTES_REQUIRES(-100 < x && x < 100)
    CERASTES_ENSURES(r, r == x + 5)
{
  int y = x;
  CERASTES_GHOST(int before = y);
  y = y + 5;
  CERASTES_CHECK(y == before + 5);
  return y;
}

int bump_raw(int x)
    CERASTES_REQUIRES(-100 < x && x < 100)
    CERASTES_ENSURES(r, r == x + 5)
{
  int y = x;
// tag::raw[]
#ifdef __CERASTES__
  [[cerastes::ghost(int before = y)]];
#endif
// end::raw[]
  y = y + 5;
  CERASTES_CHECK(y == before + 5);
  return y;
}
