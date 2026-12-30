// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: counts of zero and below of a range over matrices
// Pre-registered (M4.8 session 1, pairs) from the outcomes that audit A3 of M4.5e1e2 measured for its probe y04_counts.c, before this file's first run

#include <cerastes.h>

int none([[maybe_unused]] int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n))
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && r == 0)
{
  (void)n;
  return 0;
}

int ok_zero(void)
    CERASTES_ENSURES(r, r == 5)
{
  int c[2][2][3] = {};
  c[1][1][1] = 5;
  none(c, 0);
  return c[1][1][1];
}
