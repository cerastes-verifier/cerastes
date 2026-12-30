// expect: error permission @ L41
// expect: error check @ L52
// mode: c23, c++20
// twin: tests/memory/array_rows_param_depth3_amounts.c
// Pins: a write after a `reads` lend is refused, and the amounts are not vacuous
// Pre-registered (M4.8 session 1, pairs) from the outcomes that audit A3 of M4.5e1e2 measured for its probe z02_amounts.c, before this file's first run

#include <cerastes.h>

int rm(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && n > 0)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && r == a[0][1][2])
{
  (void)n;
  return a[0][1][2];
}

int rmc(int a[][2][3], int n, int *q)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads(*q) && n > 0)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && cerastes_reads(*q) && r == *q)
{
  (void)n;
  (void)a[0][0][0];
  return *q;
}

int rms(int a[][2][3], int n, int *p, int m)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(p, m) && n > 0 && m > 0)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && cerastes_reads_range(p, m) && r == p[0])
{
  (void)n;
  (void)m;
  return p[0];
}

int bad_reads_holder_write_after(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && n > 1)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n))
{
  rmc(a, n, &a[1][1][2]);
  a[1][1][2] = 1;
  return 0;
}

int bad_vacuity_reads(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && n > 1)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n))
{
  rmc(a, n, &a[1][1][2]);
  rms(a, n, a[1][1], 3);
  rm(a, n);
  CERASTES_CHECK(1 == 2);
  return 0;
}
