// expect: error out-of-bounds @ L20
// expect: error out-of-bounds @ L20
// expect: error out-of-bounds @ L20
// expect: error permission @ L20
// expect: error permission @ L35
// expect: error permission @ L41
// expect: error postcondition @ L50
// mode: c23, c++20
// twin: tests/memory/array_rows_param_depth3_counts.c
// Pins: counts that hold nothing give no permission, a huge or negative count is refused, and a read of a cell that a zero count may not hold is refused
// Pre-registered (M4.8 session 1, pairs) from the outcomes that audit A3 of M4.5e1e2 measured for its probe y04_counts.c, before this file's first run

#include <cerastes.h>

int bad_any(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n))
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && r == 0)
{
  (void)n;
  (void)a[0][0][0];
  return 0;
}

int none(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n))
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && r == 0)
{
  (void)n;
  return 0;
}

int bad_negative(void)
{
  int c[2][2][3] = {};
  return none(c, -1);
}

int bad_huge(void)
{
  int c[2][2][3] = {};
  return none(c, 2147483647);
}

int bad_zero_then_claim(void)
    CERASTES_ENSURES(r, r == 5)
{
  int c[2][2][3] = {};
  c[1][1][1] = 5;
  none(c, 2);
  return c[1][1][1];
}
