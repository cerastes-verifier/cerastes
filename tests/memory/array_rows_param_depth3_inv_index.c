// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: an index outside the range in a loop invariant over matrices
// Pre-registered (M4.8 session 1, pairs) from the outcomes that audit A3 of M4.5e1e2 measured for its probe l2c_inv_oob.c, before this file's first run

#include <cerastes.h>

int ok_inv_in_bounds([[maybe_unused]] int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && n > 0)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n))
{
  (void)n;
  int l = 0;
  CERASTES_INVARIANT(0 <= l && l <= 3 && (l == 3 || a[0][1][l] == a[0][0][0] || a[0][1][l] != a[0][0][0]))
  CERASTES_DECREASES(3 - l)
  while (l < 3)
  {
    l = l + 1;
  }
  return 0;
}
