// expect: error postcondition @ L86
// expect: error postcondition @ L93
// expect: error postcondition @ L100
// expect: error postcondition @ L109
// expect: error postcondition @ L118
// expect: error postcondition @ L127
// expect: error check @ L135
// mode: c23, c++20
// twin: tests/memory/array_rows_param_depth3_sequenced.c
// Pins: an unsequenced form among them is refused
// Pre-registered (M4.8 session 1, pairs) from the outcomes that audit A3 of M4.5e1e2 measured for its probe s1e_sequenced.c, before this file's first run

#include <cerastes.h>

int wm(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 0)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && a[0][1][2] == 7 && r == 0)
{
  (void)n;
  a[0][1][2] = 7;
  return 0;
}

int rm(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && n > 0)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && r == a[0][1][2])
{
  (void)n;
  return a[0][1][2];
}

int wr(int b[][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(b, n) && n > 0)
    CERASTES_ENSURES(r, cerastes_owns_range(b, n) && b[0][2] == 8 && r == 0)
{
  (void)n;
  b[0][2] = 8;
  return 0;
}

int rr(int b[][3], int n)
    CERASTES_REQUIRES(cerastes_reads_range(b, n) && n > 0)
    CERASTES_ENSURES(r, cerastes_reads_range(b, n) && r == b[0][2])
{
  (void)n;
  return b[0][2];
}

int ws(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 0)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && p[0] == 9 && r == 0)
{
  (void)n;
  p[0] = 9;
  return 0;
}

int rs(int *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && n > 0)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == p[0])
{
  (void)n;
  return p[0];
}

int wc(int *q)
    CERASTES_REQUIRES(cerastes_owns(*q))
    CERASTES_ENSURES(r, cerastes_owns(*q) && *q == 6 && r == 0)
{
  *q = 6;
  return 0;
}

int rc(int *q)
    CERASTES_REQUIRES(cerastes_reads(*q))
    CERASTES_ENSURES(r, cerastes_reads(*q) && r == *q)
{
  return *q;
}

int bad_comma(void)
    CERASTES_ENSURES(r, r == 0)
{
  int c[2][2][3] = {};
  int x = (wm(c, 2), c[0][1][2]);
  return x;
}

int bad_and(void)
    CERASTES_ENSURES(r, r == 1)
{
  int c[2][2][3] = {};
  return wm(c, 2) == 0 && c[0][1][2] == 0;
}

int bad_cond(void)
    CERASTES_ENSURES(r, r == 0)
{
  int c[2][2][3] = {};
  return wm(c, 2) ? 1 : c[0][1][2];
}

int bad_stmt_written(void)
    CERASTES_ENSURES(r, r == 1)
{
  int c[2][2][3] = {};
  c[0][1][2] = 1;
  wm(c, 1);
  return c[0][1][2];
}

int bad_stmt_owned_other_cell(void)
    CERASTES_ENSURES(r, r == 3)
{
  int c[2][2][3] = {};
  c[1][0][0] = 3;
  wm(c, 2);
  return c[1][0][0];
}

int bad_stmt_owned_same_matrix(void)
    CERASTES_ENSURES(r, r == 3)
{
  int c[2][2][3] = {};
  c[0][0][0] = 3;
  wm(c, 1);
  return c[0][0][0];
}

int bad_vacuity(void)
{
  int c[2][2][3] = {};
  wm(c, 2);
  rm(c, 2);
  CERASTES_CHECK(1 == 2);
  return 0;
}
