// expect: error uninitialized @ L17
// mode: c23, c++20
// twin: tests/scalar/guard_kept_local.c
// Pins: 0019 item 2 and 0010 item 11: the guard's 5 changed to 6 is a weaker check, and it reads `y` when `x` is 5
#include <cerastes.h>

int by_check(int x)
    CERASTES_REQUIRES(x >= 0)
    CERASTES_ENSURES(r, r == x - 5)
{
  int y;
  int r = 0;
  if (x != 5) {
    y = x - 5;
    r = y;
  }
  CERASTES_CHECK(x == 6 || y > 0 || x < 6);
  return r;
}
