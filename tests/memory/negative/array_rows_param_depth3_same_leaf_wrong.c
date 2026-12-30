// expect: error check @ L23
// expect: error check @ L42
// expect: error permission @ L57
// expect: error permission @ L74
// mode: c23, c++20
// twin: tests/memory/array_rows_param_depth3_same_leaf.c
// Pins: a kept value of a range that the loop writes is refused
// Pre-registered (M4.8 session 1, pairs) from the outcomes that audit A3 of M4.5e1e2 measured for its probe f01_same_leaf.c, before this file's first run

#include <cerastes.h>

int bad_rows2_vacuity(int a[][2][3], int n, int b[][2], int m)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(b, m) && n > 1 && m > 1)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && cerastes_reads_range(b, m))
{
  (void)n;
  (void)m;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3)
  {
    CERASTES_CHECK(1 == 2);
    i = i + 1;
  }
  return 0;
}

int bad_rows2_vacuity_after(int a[][2][3], int n, int b[][2], int m)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(b, m) && n > 1 && m > 1)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && cerastes_reads_range(b, m))
{
  (void)n;
  (void)m;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3)
  {
    i = i + 1;
  }
  CERASTES_CHECK(1 == 2);
  return 0;
}

int bad_rows2_write(int a[][2][3], int n, int b[][2], int m)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(b, m) && n > 1 && m > 1)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && cerastes_reads_range(b, m))
{
  (void)n;
  (void)m;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3)
  {
    b[1][1] = i;
    i = i + 1;
  }
  return 0;
}

int bad_rows2_write_matrix(int a[][2][3], int n, int b[][2], int m)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(b, m) && n > 1 && m > 1)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && cerastes_reads_range(b, m))
{
  (void)n;
  (void)m;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3)
  {
    a[1][1][2] = i;
    i = i + 1;
  }
  return 0;
}
