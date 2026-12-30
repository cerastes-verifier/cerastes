// expect: error postcondition @ L42
// expect: error invariant-preserved @ L50
// expect: error postcondition @ L73
// expect: error postcondition @ L90
// expect: error check @ L108
// mode: c23, c++20
// twin: tests/memory/array_rows_param_depth3_loop_callee.c
// Pins: a loop whose callee writes what the invariant does not hold, or claims the value kept, is refused
// Pre-registered (M4.8 session 1, pairs) from the outcomes that audit A3 of M4.5e1e2 measured for its probe l1d_callee.c, before this file's first run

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

int bad_loop_owns_callee_keeps(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 1 && a[1][1][1] == 5)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && r == 5)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3)
  {
    wm(a, n);
    i = i + 1;
  }
  return a[1][1][1];
}

int bad_loop_owns_callee_inv(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 1 && a[1][1][1] == 5)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && a[1][1][1] == 5)
  CERASTES_DECREASES(3 - i)
  while (i < 3)
  {
    wm(a, n);
    i = i + 1;
  }
  return 0;
}

int bad_cube_loop_owns_callee(void)
    CERASTES_ENSURES(r, r == 5)
{
  int c[2][2][3] = {};
  c[1][1][1] = 5;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3)
  {
    wm(c, 2);
    i = i + 1;
  }
  return c[1][1][1];
}

int bad_other_range_written(int a[][2][3], int n, int *p, int m)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && cerastes_owns_range(p, m) && n > 0 && m > 0 && a[0][0][0] == 3)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && cerastes_owns_range(p, m) && r == 3)
{
  (void)m;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3)
  {
    wm(a, n);
    p[0] = i;
    i = i + 1;
  }
  return a[0][0][0];
}

int bad_loop_vacuity(int a[][2][3], int n, int *p, int m)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && cerastes_owns_range(p, m) && n > 0 && m > 0)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && cerastes_owns_range(p, m))
{
  (void)m;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3)
  {
    wm(a, n);
    rm(a, n);
    p[0] = i;
    i = i + 1;
  }
  CERASTES_CHECK(1 == 2);
  return 0;
}
