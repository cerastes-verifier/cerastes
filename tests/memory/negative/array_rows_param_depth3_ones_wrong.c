// expect: error permission @ L22
// expect: error out-of-bounds @ L30
// expect: error out-of-bounds @ L39
// mode: c23, c++20
// twin: tests/memory/array_rows_param_depth3_ones.c
// Pins: a second index past a bound of 1 is refused
// Pre-registered (M4.8 session 1, pairs) from the outcomes that audit A3 of M4.5e1e2 measured for its probe x17_ones.c, before this file's first run

#include <cerastes.h>

int one(int a[][1][1], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 0)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && a[n - 1][0][0] == 3 && r == 0)
{
  a[n - 1][0][0] = 3;
  return 0;
}

int bad_one_count(void)
{
  int c[1][1][1] = {};
  return one(c, 2);
}

int bad_one_index(int a[][1][1], int n, int j)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 0 && j == 1)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n))
{
  (void)n;
  a[0][j][0] = 1;
  return 0;
}

int bad_one_index_third(int a[][1][1], int n, int l)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 0 && l == 1)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n))
{
  (void)n;
  a[0][0][l] = 1;
  return 0;
}
