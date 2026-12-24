// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0019 items 2 and 4: a check or an assert reads an uninitialized local only under its guard; guard_changed_*_uninit
// change the guard's 5 to 6, a weaker clause that reads `y` when `x` is 5
#include <assert.h>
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
  CERASTES_CHECK(x == 5 || y > 0 || x < 6);
  return r;
}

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
  assert(x == 5 || y > 0 || x < 6);
  return r;
}
