// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a range of structures beside a range over matrices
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

int ok_caller(void)
    CERASTES_ENSURES(r, r == 3)
{
  int c[2][2][3] = {};
  struct A v[2] = {};
  both(c, 2, v, 2);
  return c[0][1][2] + v[0].a[2];
}

int ok_loop(int a[][2][3], int n, struct A *s, int m)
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
  return 0;
}
