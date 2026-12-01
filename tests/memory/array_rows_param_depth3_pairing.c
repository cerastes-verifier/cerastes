// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a call with two places where one is a parameter that takes matrices (int a[][2][3], row = matrix of 2 rows of 3 cells; slice 2 of Three dimensions): the matrices and the ROWS of matrix 1 of one cube (g_mr(c, 1, c[1], 2)), two cubes, two reads of one cube, a structure atom and a range over structures beside the cube: the calls that do not overlap verify, and the values written are what the caller sees
// Pre-registered from record 0064 item 13 (Three dimensions: the pairing row of two ranges over matrices compares the first cells; behind every pairing row stands the callee's precondition) and item 8 and from audit round A3's measured output of p1/p1b_rows_matrices.c (verified in both modes, snapshot c260a8b0), before any run on the joined build j3: verified. ADAPTED, not measured in this form: the helpers g_mr_rr, g_mm_rr and g_mc_rr, which sum two cells and drew overflow rows in the probe, bound the cells they sum in their requires (the probe files are the measured ones).
#include <cerastes.h>

struct S
{
  int x;
  int y;
};

int g_mr(int a[][2][3], int n, int b[][3], int m)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && cerastes_owns_range(b, m) && n > 0 && m > 0)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && cerastes_owns_range(b, m) && a[0][1][2] == 1 && b[0][2] == 2 && r == 0)
{
  (void)n;
  (void)m;
  a[0][1][2] = 1;
  b[0][2] = 2;
  return 0;
}

int g_mm(int a[][2][3], int n, int b[][2][3], int m)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && cerastes_owns_range(b, m) && n > 0 && m > 0)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && cerastes_owns_range(b, m) && a[0][1][2] == 1 && b[0][1][2] == 2 && r == 0)
{
  (void)n;
  (void)m;
  a[0][1][2] = 1;
  b[0][1][2] = 2;
  return 0;
}

int g_mst(int a[][2][3], int n, struct S *s)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && cerastes_owns(*s) && n > 0)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && cerastes_owns(*s) && a[0][1][2] == 1 && s->y == 2 && r == 0)
{
  (void)n;
  a[0][1][2] = 1;
  s->y = 2;
  return 0;
}

int g_msr(int a[][2][3], int n, struct S *s, int m)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && cerastes_owns_range(s, m) && n > 0 && m > 0)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && cerastes_owns_range(s, m) && a[0][1][2] == 1 && s[0].y == 2 && r == 0)
{
  (void)n;
  (void)m;
  a[0][1][2] = 1;
  s[0].y = 2;
  return 0;
}

int g_mr_ro(int a[][2][3], int n, int b[][3], int m)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_owns_range(b, m) && n > 0 && m > 0)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && cerastes_owns_range(b, m) && b[0][2] == 2 && r == a[0][1][2])
{
  (void)n;
  (void)m;
  b[0][2] = 2;
  return a[0][1][2];
}

int g_mr_rr(int a[][2][3], int n, int b[][3], int m)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(b, m) && n > 0 && m > 0 && -1000 <= a[0][1][2] && a[0][1][2] <= 1000 && -1000 <= b[0][2] && b[0][2] <= 1000)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && cerastes_reads_range(b, m) && r == a[0][1][2] + b[0][2])
{
  (void)n;
  (void)m;
  return a[0][1][2] + b[0][2];
}

int g_mm_rr(int a[][2][3], int n, int b[][2][3], int m)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(b, m) && n > 0 && m > 0 && -1000 <= a[0][1][2] && a[0][1][2] <= 1000 && -1000 <= b[0][1][2] && b[0][1][2] <= 1000)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && cerastes_reads_range(b, m) && r == a[0][1][2] + b[0][1][2])
{
  (void)n;
  (void)m;
  return a[0][1][2] + b[0][1][2];
}

int ok_mr(void)
    CERASTES_ENSURES(r, r == 3)
{
  int c[2][2][3] = {};
  g_mr(c, 1, c[1], 2);
  return c[0][1][2] + c[1][0][2];
}

int ok_mr_sym(int n, int i)
    CERASTES_REQUIRES(n == 1 && i == 1)
    CERASTES_ENSURES(r, r == 0)
{
  int c[2][2][3] = {};
  return g_mr(c, n, c[i], 2);
}

int ok_mr_ro(void)
    CERASTES_ENSURES(r, r == 0)
{
  int c[2][2][3] = {};
  return g_mr_ro(c, 1, c[1], 2);
}

int ok_mr_rr(void)
    CERASTES_ENSURES(r, r == 9)
{
  int c[2][2][3] = {};
  c[0][1][2] = 5;
  c[1][0][2] = 4;
  int r = g_mr_rr(c, 2, c[1], 2);
  CERASTES_CHECK(c[0][1][2] == 5 && c[1][0][2] == 4);
  return r;
}

int ok_mm_two_cubes(void)
    CERASTES_ENSURES(r, r == 3)
{
  int c[2][2][3] = {};
  int d[2][2][3] = {};
  g_mm(c, 2, d, 2);
  return c[0][1][2] + d[0][1][2];
}

int ok_mm_rr_same(void)
    CERASTES_ENSURES(r, r == 10)
{
  int c[2][2][3] = {};
  c[0][1][2] = 5;
  int r = g_mm_rr(c, 2, c, 1);
  CERASTES_CHECK(c[0][1][2] == 5);
  return r;
}

int ok_mst(void)
    CERASTES_ENSURES(r, r == 3)
{
  int c[2][2][3] = {};
  struct S s = {0, 0};
  g_mst(c, 2, &s);
  return c[0][1][2] + s.y;
}

int ok_msr(void)
    CERASTES_ENSURES(r, r == 3)
{
  int c[2][2][3] = {};
  struct S v[2] = {{0, 0}, {0, 0}};
  g_msr(c, 2, v, 2);
  return c[0][1][2] + v[0].y;
}
