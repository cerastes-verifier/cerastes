// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: two ranges of one inner type in one loop: the other range is kept
// Pre-registered (M4.8 session 1, pairs) from the outcomes that audit A3 of M4.5e1e2 measured for its probe f01_same_leaf.c, before this file's first run

#include <cerastes.h>

int ok_rows2_beside(int a[][2][3], int n, int b[][2], int m)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(b, m) && n > 1 && m > 1 && a[1][1][2] == 5 && b[1][1] == 6)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && cerastes_reads_range(b, m) && r == 11)
{
  (void)n;
  (void)m;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && a[1][1][2] == 5 && b[1][1] == 6)
  CERASTES_DECREASES(3 - i)
  while (i < 3)
  {
    i = i + 1;
  }
  return a[1][1][2] + b[1][1];
}

int ok_rows2_owns_matrix_reads_rows(int a[][2][3], int n, int b[][2], int m)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && cerastes_reads_range(b, m) && n > 1 && m > 1 && b[1][1] == 6)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && cerastes_reads_range(b, m) && r == 6)
{
  (void)n;
  (void)m;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && b[1][1] == 6)
  CERASTES_DECREASES(2 - i)
  while (i < 2)
  {
    a[i][1][2] = b[1][1];
    i = i + 1;
  }
  return b[1][1];
}

int ok_rows2_caller(void)
    CERASTES_ENSURES(r, r == 11)
{
  int c[2][2][3] = {};
  int d[2][2] = {};
  c[1][1][2] = 5;
  d[1][1] = 6;
  return ok_rows2_beside(c, 2, d, 2);
}
