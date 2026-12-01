// expect: error permission @ L73
// expect: error permission @ L79
// expect: error permission @ L85
// expect: error check @ L99
// mode: c23, c++20
// twin: tests/memory/array_rows_param_depth3_pairing.c
// Pins: two ranges over matrices of one cube passed to one callee (g_mm(c, 2, c, 2), overlapping by a prefix in both orders): the pairing row fails at the call (permission), and a false check after five calls that all verify fails (check): the calls leave a consistent state, so the checks of the positive are not vacuous. NAMED DEPARTURE from the one-call-per-function rule: bad_vacuity_pairs makes five calls (measured in the probe file, which took 62 s as one file) Rows, one per function: bad_mm_same: permission at L73; bad_mm_overlap: permission at L79; bad_mm_overlap2: permission at L85; bad_vacuity_pairs: check at L99.
// Pre-registered from record 0064 item 13 (Three dimensions: the pairing row of two ranges over matrices compares the first cells) and item 8 and from audit round A3's measured output of p1/p1b_rows_matrices.c (split) (the category at the marked line, both modes, snapshot c260a8b0), before any run on the joined build j3: one error per function, at its marked line.
#include <cerastes.h>

struct S
{
  int x;
  int y;
};

int g_mc(int a[][2][3], int n, int *q)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && cerastes_owns(*q) && n > 0)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && cerastes_owns(*q) && a[0][1][2] == 1 && *q == 2 && r == 0)
{
  (void)n;
  a[0][1][2] = 1;
  *q = 2;
  return 0;
}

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

int bad_mm_same(void)
{
  int c[2][2][3] = {};
  return g_mm(c, 2, c, 2);  // <- here
}

int bad_mm_overlap(void)
{
  int c[2][2][3] = {};
  return g_mm(c, 2, c, 1);  // <- here
}

int bad_mm_overlap2(void)
{
  int c[2][2][3] = {};
  return g_mm(c, 1, c, 2);  // <- here
}

int bad_vacuity_pairs(void)
{
  int c[2][2][3] = {};
  int d[2][2][3] = {};
  struct S s = {0, 0};
  struct S v[2] = {{0, 0}, {0, 0}};
  g_mm(c, 2, d, 2);
  g_mst(c, 2, &s);
  g_msr(c, 2, v, 2);
  g_mr(c, 1, c[1], 2);
  g_mc(c, 1, &c[1][1][2]);
  CERASTES_CHECK(1 == 2);  // <- here
  return 0;
}
