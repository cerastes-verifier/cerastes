// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a call under a guard beside an access
// Pre-registered (M4.8 session 1, pairs) from the outcomes that audit A3 of M4.5e1e2 measured for its probe f07_guarded_call.c, before this file's first run

#include <cerastes.h>

int wm(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 0)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && a[0][1][2] == 7 && r == 0)
{
  (void)n;
  a[0][1][2] = 7;
  return 0;
}

int ok_guarded(int a[][2][3], int n, int k)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 0 && a[0][1][2] == 4 && k <= 0)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && r == 4)
{
  return (k > 0 ? wm(a, n) : 0) + a[0][1][2];
}
