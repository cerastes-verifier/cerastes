// expect: error postcondition @ L30
// expect: error postcondition @ L38
// expect: error postcondition @ L46
// expect: error postcondition @ L54
// expect: error postcondition @ L62
// expect: error termination @ L74
// expect: error postcondition @ L83
// expect: error postcondition @ L92
// mode: c23, c++20
// twin: tests/memory/array_rows_param_depth3_old_decreases.c
// Pins: `cerastes_old` of the wrong cell, a changed cell, and a measure on another cell are refused
// Pre-registered (M4.8 session 1, pairs) from the outcomes that audit A3 of M4.5e1e2 measured for its probe w1d_old_dec.c, before this file's first run

#include <cerastes.h>

void ok_old(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 1 && a[1][1][2] < 100)
    CERASTES_ENSURES(cerastes_owns_range(a, n) && a[1][1][2] == cerastes_old(a[1][1][2]) + 1)
{
  (void)n;
  a[1][1][2] = a[1][1][2] + 1;
}

void bad_old_not_written(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 1 && a[1][1][2] < 100)
    CERASTES_ENSURES(cerastes_owns_range(a, n) && a[1][1][2] == cerastes_old(a[1][1][2]) + 1)
{
  (void)n;
  a[1][1][1] = a[1][1][2] + 1;
}

void bad_old_other_first(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 1 && a[1][1][2] < 100 && a[0][1][2] < 100)
    CERASTES_ENSURES(cerastes_owns_range(a, n) && a[1][1][2] == cerastes_old(a[0][1][2]) + 1)
{
  (void)n;
  a[1][1][2] = a[1][1][2] + 1;
}

void bad_old_other_second(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 1 && a[1][1][2] < 100 && a[1][0][2] < 100)
    CERASTES_ENSURES(cerastes_owns_range(a, n) && a[1][1][2] == cerastes_old(a[1][0][2]) + 1)
{
  (void)n;
  a[1][1][2] = a[1][1][2] + 1;
}

void bad_old_other_third(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 1 && a[1][1][2] < 100 && a[1][1][0] < 100)
    CERASTES_ENSURES(cerastes_owns_range(a, n) && a[1][1][2] == cerastes_old(a[1][1][0]) + 1)
{
  (void)n;
  a[1][1][2] = a[1][1][2] + 1;
}

void bad_unchanged_claim_owns(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 1)
    CERASTES_ENSURES(cerastes_owns_range(a, n) && a[1][1][2] == cerastes_old(a[1][1][2]))
{
  (void)n;
  a[1][1][2] = 4;
}

int bad_dec_other_cell(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 0 && a[0][1][2] >= 0 && a[0][1][1] >= 0)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n))
    CERASTES_DECREASES(a[0][1][1])
{
  if (a[0][1][2] == 0)
  {
    return 0;
  }
  a[0][1][2] = a[0][1][2] - 1;
  return bad_dec_other_cell(a, n);
}

int bad_caller_sees_old(void)
    CERASTES_ENSURES(r, r == 5)
{
  int c[2][2][3] = {};
  c[1][1][2] = 5;
  ok_old(c, 2);
  return c[1][1][2];
}

int bad_caller_other_cell_lost(void)
    CERASTES_ENSURES(r, r == 5)
{
  int c[2][2][3] = {};
  c[1][1][1] = 5;
  ok_old(c, 2);
  return c[1][1][1];
}
