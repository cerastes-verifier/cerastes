// expect: error postcondition @ L34
// expect: error postcondition @ L43
// expect: error postcondition @ L54
// mode: c23, c++20
// twin: tests/memory/array_rows_param_depth3_conditional.c
// Pins: a conditional call whose arm writes is not sequenced with an access beside it
// Pre-registered (M4.8 session 1, pairs) from the outcomes that audit A3 of M4.5e1e2 measured for its probe x13_conditional_calls.c, before this file's first run

#include <cerastes.h>

int wm(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 0)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && a[0][1][2] == 7 && r == 0)
{
  (void)n;
  a[0][1][2] = 7;
  return 0;
}

int rm(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && n > 0)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && r == a[0][1][2])
{
  (void)n;
  return a[0][1][2];
}

int bad_cond(int a[][2][3], int n, int k)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 1 && a[1][0][0] == 4)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && r == 4)
{
  int t = k > 0 && wm(a, n) == 0;
  (void)t;
  return a[1][0][0];
}

int bad_ternary(int a[][2][3], int n, int k)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 1 && a[1][0][0] == 4)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && r == 4)
{
  int t = k > 0 ? wm(a, n) : rm(a, n);
  (void)t;
  return a[1][0][0];
}

int bad_if(int a[][2][3], int n, int k)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 1 && a[1][0][0] == 4)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && r == 4)
{
  if (k > 0)
  {
    wm(a, 2);
  }
  return a[1][0][0];
}
