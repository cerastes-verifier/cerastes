// expect: error uninitialized @ L18
// mode: c23, c++20
// twin: tests/scalar/guard_kept_local.c
// Pins: 0019 item 2 and 0015: the guard's 5 changed to 6 is a weaker assert, and it reads `y` when `x` is 5
#include <assert.h>
#include <cerastes.h>

int by_assert(int x)
    CERASTES_REQUIRES(x >= 0)
    CERASTES_ENSURES(r, r == x - 5)
{
  int y;
  int r = 0;
  if (x != 5) {
    y = x - 5;
    r = y;
  }
  assert(x == 6 || y > 0 || x < 6);
  return r;
}
