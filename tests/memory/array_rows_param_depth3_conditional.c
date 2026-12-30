// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: calls in the branches of a conditional expression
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

int ok_cond(int a[][2][3], int n, int k)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 1 && a[1][0][0] == 4 && k <= 0)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && r == 4)
{
  int t = k > 0 && wm(a, n) == 0;
  (void)t;
  return a[1][0][0];
}

int ok_ternary_reads(int a[][2][3], int n, int k)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 1 && a[1][0][0] == 4)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && r == 4)
{
  int t = k > 0 ? rm(a, 1) : rm(a, n);
  (void)t;
  return a[1][0][0];
}

int ok_if_outside(int a[][2][3], int n, int k)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 1 && a[1][0][0] == 4)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && r == 4)
{
  (void)n;
  if (k > 0)
  {
    wm(a, 1);
  }
  return a[1][0][0];
}
