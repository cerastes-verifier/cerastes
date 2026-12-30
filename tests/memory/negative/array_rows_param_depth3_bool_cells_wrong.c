// expect: error postcondition @ L25
// expect: error postcondition @ L33
// expect: error permission @ L42
// mode: c23, c++20
// twin: tests/memory/array_rows_param_depth3_bool_cells.c
// Pins: a wrong claim about a `bool` cell and an `int` range passed for a `bool` one are refused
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

int bad_b_caller(void)
    CERASTES_ENSURES(r, r == 1)
{
  bool c[2][2][3] = {};
  ok_b(c, 2);
  return c[1][1][1] ? 1 : 0;
}

int bad_b_caller_lost(void)
    CERASTES_ENSURES(r, r == 0)
{
  bool c[2][2][3] = {};
  ok_b(c, 2);
  return c[0][0][0] ? 1 : 0;
}

int bad_b_int_cube(void)
{
  int c[2][2][3] = {};
  int *q = &c[0][0][0];
  (void)!q;
  bool d[2][2][3] = {};
  ok_b(d, 3);
  return 0;
}
