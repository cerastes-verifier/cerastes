// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: `cerastes_old` and `decreases` over cells of a range over matrices
// Pre-registered (M4.8 session 1, pairs) from the outcomes that audit A3 of M4.5e1e2 measured for its probe w1d_old_dec.c, before this file's first run

#include <cerastes.h>

void ok_old(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 1 && a[1][1][2] < 100)
    CERASTES_ENSURES(cerastes_owns_range(a, n) && a[1][1][2] == cerastes_old(a[1][1][2]) + 1)
{
  (void)n;
  a[1][1][2] = a[1][1][2] + 1;
}

int ok_dec(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 0 && a[0][1][2] >= 0)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n))
    CERASTES_DECREASES(a[0][1][2])
{
  if (a[0][1][2] == 0)
  {
    return 0;
  }
  a[0][1][2] = a[0][1][2] - 1;
  return ok_dec(a, n);
}

int ok_caller_sees_old(void)
    CERASTES_ENSURES(r, r == 6)
{
  int c[2][2][3] = {};
  c[1][1][2] = 5;
  ok_old(c, 2);
  return c[1][1][2];
}
