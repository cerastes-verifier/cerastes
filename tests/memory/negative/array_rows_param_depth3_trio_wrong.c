// expect: error permission @ L37
// expect: error permission @ L43
// expect: error permission @ L50
// expect: error unsequenced @ L58
// mode: c23, c++20
// twin: tests/memory/array_rows_param_depth3_trio.c
// Pins: three places of one cube where the cell lies in the rows, the cell lies in the matrices and the rows lie in the matrices (permission at the call, one function each), and two calls over matrices of two shapes that share a cube in one expression (unsequenced) Rows, one per function: bad_trio_cell_in_rows: permission at L37; bad_trio_cell_in_matrices: permission at L43; bad_trio_rows_in_matrices: permission at L50; bad_two_shapes_one_expr: unsequenced at L58.
// Pre-registered from record 0064 item 13 (Three dimensions: pairing rows of three places; sequencing of two calls) and items 8 and 11 and from audit round A3's measured output of z1/z03_trio.c (the category at the marked line, both modes, snapshot c260a8b0), before any run on the joined build j3: one error per function, at its marked line.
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

int bad_trio_cell_in_rows(void)
{
  int c[2][2][3] = {};
  return g3(c, 1, c[1], 2, &c[1][1][0]);  // <- here
}

int bad_trio_cell_in_matrices(void)
{
  int c[2][2][3] = {};
  return g3(c, 1, c[1], 1, &c[0][1][0]);  // <- here
}

int bad_trio_rows_in_matrices(void)
{
  int c[2][2][3] = {};
  int x = 0;
  return g3(c, 2, c[1], 1, &x);  // <- here
}

int bad_two_shapes_one_expr(void)
{
  int c[2][2][3] = {};
  int d[2][3][2] = {};
  int f[2][3][2] = {};
  return g2s(c, 2, d, 2) + g2s(c, 1, f, 2);  // <- here
}
