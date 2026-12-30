// expect: error division-by-zero @ L20
// expect: error division-by-zero @ L28
// expect: error division-by-zero @ L36
// expect: error division-by-zero @ L44
// expect: error division-by-zero @ L52
// expect: error division-by-zero @ L60
// expect: error division-by-zero @ L68
// expect: error division-by-zero @ L77
// expect: error division-by-zero @ L86
// expect: error division-by-zero @ L95
// expect: error division-by-zero @ L104
// mode: c23, c++20
// twin: tests/memory/array_rows_param_depth3_clause_cells.c
// Pins: another index, range or object in the precondition does not make the divisor of the postcondition nonzero, and two equal cells cannot be assumed to differ
// Pre-registered (M4.8 session 1, pairs) from the outcomes that audit A3 of M4.5e1e2 measured for its probe w1b_clause.c, before this file's first run

#include <cerastes.h>

int bad_first(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && n > 1 && a[0][1][2] != 0 && 10 / a[1][1][2] < 11)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n))
{
  (void)n;
  return 0;
}

int bad_second(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && n > 1 && a[1][0][2] != 0 && 10 / a[1][1][2] < 11)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n))
{
  (void)n;
  return 0;
}

int bad_third(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && n > 1 && a[1][1][1] != 0 && 10 / a[1][1][2] < 11)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n))
{
  (void)n;
  return 0;
}

int bad_vacuity_two_cells(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && n > 1 && a[0][1][2] == 5 && a[1][1][2] == 7 && 10 / (a[0][1][2] - 5) == 0)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n))
{
  (void)n;
  return 0;
}

int bad_vacuity_second(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 1 && a[1][0][2] == 5 && a[1][1][2] == 7 && 10 / (a[1][0][2] - 5) == 0)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n))
{
  (void)n;
  return 0;
}

int bad_vacuity_third(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 1 && a[1][1][0] == 5 && a[1][1][2] == 7 && 10 / (a[1][1][0] - 5) == 0)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n))
{
  (void)n;
  return 0;
}

int bad_two_formals(int a[][2][3], int n, int b[][2][3], int m)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(b, m) && n > 0 && m > 0 && a[0][1][2] != 0 && 10 / b[0][1][2] < 11)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && cerastes_reads_range(b, m))
{
  (void)n;
  (void)m;
  return 0;
}

int bad_two_formals_owns_reads(int a[][2][3], int n, int b[][2][3], int m)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && cerastes_reads_range(b, m) && n > 0 && m > 0 && a[0][1][2] != 0 && 10 / b[0][1][2] < 11)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && cerastes_reads_range(b, m))
{
  (void)n;
  (void)m;
  return 0;
}

int bad_matrix_vs_rowparam(int a[][2][3], int n, int b[][3], int m)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(b, m) && n > 0 && m > 1 && a[0][1][2] != 0 && 10 / b[1][2] < 11)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && cerastes_reads_range(b, m))
{
  (void)n;
  (void)m;
  return 0;
}

int bad_matrix_vs_scalar(int a[][2][3], int n, int *p, int m)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(p, m) && n > 0 && m > 2 && a[0][1][2] != 0 && 10 / p[2] < 11)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && cerastes_reads_range(p, m))
{
  (void)n;
  (void)m;
  return 0;
}

int bad_matrix_vs_cell(int a[][2][3], int n, int *q)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads(*q) && n > 0 && a[0][1][2] != 0 && 10 / *q < 11)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && cerastes_reads(*q))
{
  (void)n;
  return 0;
}
