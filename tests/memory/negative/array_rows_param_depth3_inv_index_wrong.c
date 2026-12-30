// expect: error permission @ L23
// expect: error permission @ L38
// expect: error permission @ L53
// expect: error permission @ L68
// expect: error permission @ L83
// expect: error permission @ L98
// expect: error permission @ L112
// expect: error permission @ L127
// expect: error permission @ L142
// expect: error permission @ L158
// mode: c23, c++20
// twin: tests/memory/array_rows_param_depth3_inv_index.c
// Pins: an index outside the range, or no atom, in an invariant is refused
// Pre-registered (M4.8 session 1, pairs) from the outcomes that audit A3 of M4.5e1e2 measured for its probe l2c_inv_oob.c, before this file's first run

#include <cerastes.h>

int bad_inv_first_high(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && n > 0)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && (a[n][0][0] == a[0][0][0] || a[n][0][0] != a[0][0][0]))
  CERASTES_DECREASES(3 - i)
  while (i < 3)
  {
    i = i + 1;
  }
  return 0;
}

int bad_inv_second_high(int a[][2][3], int n, int j)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && n > 0 && j == 2)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n))
{
  (void)n;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && (a[0][j][0] == a[0][0][0] || a[0][j][0] != a[0][0][0]))
  CERASTES_DECREASES(3 - i)
  while (i < 3)
  {
    i = i + 1;
  }
  return 0;
}

int bad_inv_third_high(int a[][2][3], int n, int l)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && n > 0 && l == 3)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n))
{
  (void)n;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && (a[0][1][l] == a[0][0][0] || a[0][1][l] != a[0][0][0]))
  CERASTES_DECREASES(3 - i)
  while (i < 3)
  {
    i = i + 1;
  }
  return 0;
}

int bad_inv_first_neg(int a[][2][3], int n, int k)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 0 && k == -1)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n))
{
  (void)n;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && (a[k][0][0] == a[0][0][0] || a[k][0][0] != a[0][0][0]))
  CERASTES_DECREASES(3 - i)
  while (i < 3)
  {
    i = i + 1;
  }
  return 0;
}

int bad_inv_second_neg(int a[][2][3], int n, int k)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 1 && k == -1)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n))
{
  (void)n;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && (a[1][k][0] == a[0][0][0] || a[1][k][0] != a[0][0][0]))
  CERASTES_DECREASES(3 - i)
  while (i < 3)
  {
    i = i + 1;
  }
  return 0;
}

int bad_inv_third_neg(int a[][2][3], int n, int k)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 1 && k == -1)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n))
{
  (void)n;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && (a[0][1][k] == a[0][0][0] || a[0][1][k] != a[0][0][0]))
  CERASTES_DECREASES(3 - i)
  while (i < 3)
  {
    i = i + 1;
  }
  return 0;
}

int bad_inv_back_edge_first(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && n > 0)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && (a[i][0][0] == a[0][0][0] || a[i][0][0] != a[0][0][0]))
  CERASTES_DECREASES(n - i)
  while (i < n)
  {
    i = i + 1;
  }
  return 0;
}

int bad_inv_back_edge_second(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && n > 0)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n))
{
  (void)n;
  int j = 0;
  CERASTES_INVARIANT(0 <= j && j <= 2 && (a[0][j][0] == a[0][0][0] || a[0][j][0] != a[0][0][0]))
  CERASTES_DECREASES(2 - j)
  while (j < 2)
  {
    j = j + 1;
  }
  return 0;
}

int bad_inv_back_edge_third(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && n > 0)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n))
{
  (void)n;
  int l = 0;
  CERASTES_INVARIANT(0 <= l && l <= 3 && (a[0][1][l] == a[0][0][0] || a[0][1][l] != a[0][0][0]))
  CERASTES_DECREASES(3 - l)
  while (l < 3)
  {
    l = l + 1;
  }
  return 0;
}

int bad_inv_other_shape(int a[][2][3], int n, int b[][3][2], int m, int j, int l)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(b, m) && n > 0 && m > 0 && j == 2 && l == 1)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && cerastes_reads_range(b, m))
{
  (void)n;
  (void)m;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && (b[0][j][l] == a[0][0][0] || b[0][j][l] != a[0][0][0]) && (a[0][j][l] == a[0][0][0] || a[0][j][l] != a[0][0][0]))
  CERASTES_DECREASES(3 - i)
  while (i < 3)
  {
    i = i + 1;
  }
  return 0;
}
