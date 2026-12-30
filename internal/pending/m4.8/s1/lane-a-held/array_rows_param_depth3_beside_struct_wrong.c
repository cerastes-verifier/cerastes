// expect: error overflow @ L34
// expect: error postcondition @ L34
// expect: error check @ L51
// mode: c23, c++20
// twin: tests/memory/array_rows_param_depth3_beside_struct.c
// Pins: a wrong claim about either after a call is refused
// Pre-registered (M4.8 session 1, pairs) from the outcomes that audit A3 of M4.5e1e2 measured for its probe x03_struct_range_beside.c, before this file's first run

#include <cerastes.h>

struct A
{
  int n;
  int a[3];
};

int both(int a[][2][3], int n, struct A *s, int m)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && cerastes_owns_range(s, m) && n > 0 && m > 0)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && cerastes_owns_range(s, m) && a[0][1][2] == 1 && s[0].a[2] == 2 && r == 0)
{
  (void)n;
  (void)m;
  a[0][1][2] = 1;
  s[0].a[2] = 2;
  return 0;
}

int bad_caller_value(void)
    CERASTES_ENSURES(r, r == 0)
{
  int c[2][2][3] = {};
  struct A v[2] = {};
  both(c, 2, v, 2);
  return c[1][1][1] + v[1].a[1];
}

int bad_loop_vacuity(int a[][2][3], int n, struct A *s, int m)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && cerastes_owns_range(s, m) && n > 0 && m > 0)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && cerastes_owns_range(s, m) && r == 0)
{
  (void)m;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n)
  {
    a[i][1][2] = s[0].n;
    s[0].a[1] = i;
    i = i + 1;
  }
  CERASTES_CHECK(1 == 2);
  return 0;
}
