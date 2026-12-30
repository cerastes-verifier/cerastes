// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: matrices with bounds of 1
// Pre-registered (M4.8 session 1, pairs) from the outcomes that audit A3 of M4.5e1e2 measured for its probe x17_ones.c, before this file's first run

#include <cerastes.h>

int one(int a[][1][1], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 0)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && a[n - 1][0][0] == 3 && r == 0)
{
  a[n - 1][0][0] = 3;
  return 0;
}

int ok_one(void)
    CERASTES_ENSURES(r, r == 3)
{
  int c[1][1][1] = {};
  one(c, 1);
  return c[0][0][0];
}
