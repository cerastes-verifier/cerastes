// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: the matrices of a cube beside a cell of another object or of the same cube that the matrices do not cover, and beside a range of scalars: the calls that do not overlap verify
// Pre-registered from record 0064 item 13 (Three dimensions: the pairing row of a range over matrices against a cell or a range of scalars) and item 8 and from audit round A3's measured output of p1/p1a_cell_scalar.c (verified in both modes, snapshot c260a8b0), before any run on the joined build j3: verified. ADAPTED, not measured in this form: the helper g_mc_rr bounds the cells it sums in its requires.
#include <cerastes.h>

int g_mc(int a[][2][3], int n, int *q)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && cerastes_owns(*q) && n > 0)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && cerastes_owns(*q) && a[0][1][2] == 1 && *q == 2 && r == 0)
{
  (void)n;
  a[0][1][2] = 1;
  *q = 2;
  return 0;
}

int g_ms(int a[][2][3], int n, int *p, int m)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && cerastes_owns_range(p, m) && n > 0 && m > 0)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && cerastes_owns_range(p, m) && a[0][1][2] == 1 && p[0] == 2 && r == 0)
{
  (void)n;
  (void)m;
  a[0][1][2] = 1;
  p[0] = 2;
  return 0;
}

int g_mc_rr(int a[][2][3], int n, int *q)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads(*q) && n > 0 && -1000 <= a[0][1][2] && a[0][1][2] <= 1000 && -1000 <= *q && *q <= 1000)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && cerastes_reads(*q) && r == a[0][1][2] + *q)
{
  (void)n;
  return a[0][1][2] + *q;
}

int ok_mc(void)
    CERASTES_ENSURES(r, r == 3)
{
  int c[2][2][3] = {};
  g_mc(c, 1, &c[1][1][2]);
  return c[0][1][2] + c[1][1][2];
}

int ok_mc_sym(int n, int i, int j, int l)
    CERASTES_REQUIRES(n == 1 && i == 1 && 0 <= j && j < 2 && 0 <= l && l < 3)
    CERASTES_ENSURES(r, r == 0)
{
  int c[2][2][3] = {};
  return g_mc(c, n, &c[i][j][l]);
}

int ok_mc_rr(void)
    CERASTES_ENSURES(r, r == 10)
{
  int c[2][2][3] = {};
  c[0][1][2] = 5;
  int r = g_mc_rr(c, 2, &c[0][1][2]);
  CERASTES_CHECK(c[0][1][2] == 5 && c[1][1][1] == 0);
  return r;
}

int ok_ms(void)
    CERASTES_ENSURES(r, r == 3)
{
  int c[2][2][3] = {};
  g_ms(c, 1, c[1][1], 3);
  return c[0][1][2] + c[1][1][0];
}
