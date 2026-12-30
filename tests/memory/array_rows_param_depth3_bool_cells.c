// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: matrices of `bool` cells
// Pre-registered (M4.8 session 1, pairs) from the outcomes that audit A3 of M4.5e1e2 measured for its probe x08a_bool_cells.c, before this file's first run

#include <cerastes.h>

bool ok_b(bool a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 1 && !a[1][0][2])
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && a[1][1][2] && !a[1][0][2] && r)
{
  (void)n;
  a[1][1][2] = true;
  return a[1][1][2];
}

int ok_b_caller(void)
    CERASTES_ENSURES(r, r == 1)
{
  bool c[2][2][3] = {};
  ok_b(c, 2);
  return c[1][1][2] ? 1 : 0;
}
