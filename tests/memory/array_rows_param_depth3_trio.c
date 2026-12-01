// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: three places in one contract (a range over matrices, a range over rows and a cell of one cube, which are apart) and two ranges over matrices of different inner shapes (int a[][2][3] and int b[][3][2]) over two cubes, once and twice in one expression
// Pre-registered from record 0064 item 13 (Three dimensions: pairing rows of three places; sequencing of two calls) and items 8 and 11 and from audit round A3's measured output of z1/z03_trio.c (verified in both modes, snapshot c260a8b0), before any run on the joined build j3: verified.
#include <cerastes.h>

int g3(int a[][2][3], int n, int b[][3], int m, int *q)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && cerastes_owns_range(b, m) && cerastes_owns(*q) && n > 0 && m > 0)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && cerastes_owns_range(b, m) && cerastes_owns(*q) && r == 0)
{
  (void)n;
  (void)m;
  a[0][0][0] = 1;
  b[0][0] = 2;
  *q = 3;
  return 0;
}

int g2s(int a[][2][3], int n, int b[][3][2], int m)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && cerastes_owns_range(b, m) && n > 0 && m > 0)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && cerastes_owns_range(b, m) && a[0][1][2] == 1 && b[0][2][1] == 2 && r == 0)
{
  (void)n;
  (void)m;
  a[0][1][2] = 1;
  b[0][2][1] = 2;
  return 0;
}

int ok_trio(void)
    CERASTES_ENSURES(r, r == 6)
{
  int c[2][2][3] = {};
  g3(c, 1, c[1], 1, &c[1][1][0]);
  CERASTES_CHECK(1 == 1);
  return 6;
}

int ok_two_shapes(void)
    CERASTES_ENSURES(r, r == 3)
{
  int c[2][2][3] = {};
  int d[2][3][2] = {};
  g2s(c, 2, d, 2);
  return c[0][1][2] + d[0][2][1];
}

int ok_two_shapes_one_expr(void)
    CERASTES_ENSURES(r, r == 0)
{
  int c[2][2][3] = {};
  int d[2][3][2] = {};
  int e[2][2][3] = {};
  int f[2][3][2] = {};
  return g2s(c, 2, d, 2) + g2s(e, 2, f, 2);
}
