// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: the sequencing of two calls in one expression where one takes a parameter that takes matrices (int a[][2][3], row = matrix of 2 rows of 3 cells; slice 2 of Three dimensions) and the other a range of ROWS (wr(c[1], 2)), of scalars (ws(c[1][1], 3)) or a cell (wc(&c[1][1][2])): the pairs that do not overlap verify (a matrix range of 1 beside the rows of matrix 1, two reads, a read beside a read of rows, another cube, symbolic indexes that are provably apart)
// Pre-registered from record 0064 item 13 (Three dimensions: sequencing keys and rows hold every index of the path) and item 11 and from audit round A3's measured output of s1/s1a_calls.c and s1/s1b_calls2.c (verified in both modes, snapshot c260a8b0), before any run on the joined build j3: verified.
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

int ok_rm_rm(void)
    CERASTES_ENSURES(r, r == 0)
{
  int c[2][2][3] = {};
  return rm(c, 2) + rm(c, 2);
}

int ok_wm_other_cube(void)
    CERASTES_ENSURES(r, r == 0)
{
  int c[2][2][3] = {};
  int d[2][2][3] = {};
  return wm(c, 2) + wm(d, 2);
}

int ok_wm1_wr_c1(void)
    CERASTES_ENSURES(r, r == 0)
{
  int c[2][2][3] = {};
  return wm(c, 1) + wr(c[1], 2);
}

int ok_wm1_ws_c1(void)
    CERASTES_ENSURES(r, r == 0)
{
  int c[2][2][3] = {};
  return wm(c, 1) + ws(c[1][1], 3);
}

int ok_wm1_wc_c1(void)
    CERASTES_ENSURES(r, r == 0)
{
  int c[2][2][3] = {};
  return wm(c, 1) + wc(&c[1][1][2]);
}

int ok_rm_rr(void)
    CERASTES_ENSURES(r, r == 0)
{
  int c[2][2][3] = {};
  return rm(c, 2) + rr(c[1], 2);
}

int ok_rm_rs_rc(void)
    CERASTES_ENSURES(r, r == 0)
{
  int c[2][2][3] = {};
  return rm(c, 2) + rs(c[1][1], 3) + rc(&c[0][1][2]);
}

int ok_sym_wm_wr(int n, int i)
    CERASTES_REQUIRES(n == 1 && i == 1)
    CERASTES_ENSURES(r, r == 0)
{
  int c[2][2][3] = {};
  return wm(c, n) + wr(c[i], 2);
}

int ok_sym_wm_wc(int n, int i, int j, int l)
    CERASTES_REQUIRES(n == 1 && i == 1 && 0 <= j && j < 2 && 0 <= l && l < 3)
    CERASTES_ENSURES(r, r == 0)
{
  int c[2][2][3] = {};
  return wm(c, n) + wc(&c[i][j][l]);
}
