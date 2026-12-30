// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: the amounts a range over matrices lends (`reads` holder, a loop, two lends)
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

int rms([[maybe_unused]] int a[][2][3], int n, int *p, int m)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(p, m) && n > 0 && m > 0)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && cerastes_reads_range(p, m) && r == p[0])
{
  (void)n;
  (void)m;
  return p[0];
}

int ok_reads_holder_cell_inside(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && n > 1 && a[1][1][2] == 5)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && r == 5 && a[1][1][2] == 5)
{
  return rmc(a, n, &a[1][1][2]);
}

int ok_reads_holder_row_inside(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && n > 1 && a[1][1][0] == 5)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && r == 5)
{
  return rms(a, n, a[1][1], 3);
}

int ok_reads_holder_loop(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && n > 1 && a[0][1][2] == 5)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && r == 5)
{
  int i = 0;
  int s = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && (i == 0 || s == 5))
  CERASTES_DECREASES(3 - i)
  while (i < 3)
  {
    s = rm(a, n);
    i = i + 1;
  }
  return s;
}

int ok_owner_lends_twice_then_writes(void)
    CERASTES_ENSURES(r, r == 6)
{
  int c[2][2][3] = {};
  c[1][1][2] = 5;
  int x = rmc(c, 2, &c[1][1][2]);
  int y = rms(c, 2, c[1][1], 3);
  c[1][1][2] = x + 1 + y;
  return c[1][1][2];
}
