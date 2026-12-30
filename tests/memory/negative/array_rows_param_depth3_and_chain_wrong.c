// expect: error postcondition @ L31
// expect: error unsequenced @ L37
// expect: error postcondition @ L52
// mode: c23, c++20
// twin: tests/memory/array_rows_param_depth3_and_chain.c
// Pins: a chain that claims a value no call gave is refused
// Pre-registered (M4.8 session 1, pairs) from the outcomes that audit A3 of M4.5e1e2 measured for its probe q07_and_chain.c, before this file's first run

#include <cerastes.h>

int wm(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 0)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && a[0][1][2] == 7 && r == 0)
{
  (void)n;
  a[0][1][2] = 7;
  return 0;
}

int two(int x, int y)
    CERASTES_ENSURES(r, r == y)
{
  (void)x;
  return y;
}

int bad_chain(void)
    CERASTES_ENSURES(r, r == 1)
{
  int c[2][2][3] = {};
  return c[0][1][2] == 0 && wm(c, 2) == 0 && c[0][1][2] == 0;
}

int bad_args(void)
{
  int c[2][2][3] = {};
  return two(c[0][1][2], wm(c, 2));
}

int bad_loop_cond(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 0 && a[0][1][2] == 3)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && r == 3)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 1)
  CERASTES_DECREASES(1 - i)
  while (i < 1 && a[0][1][2] != 7)
  {
    wm(a, n);
    i = i + 1;
  }
  return a[0][1][2];
}
