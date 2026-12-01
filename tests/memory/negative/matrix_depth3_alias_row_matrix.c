// expect: error permission @ L20
// expect: error permission @ L28
// mode: c23, c++20
// twin: tests/memory/matrix_depth3_alias_disjoint.c
// Pins: 0064 items 13, 7 and 8 (audit round A1 finding 3 (c), the alias traps through a cube): a row and the matrix that holds it, in a cube c[2][2][3]: the two objects the callee owns are one object once, so the pairing row fails at the call (permission), at constant indexes and again at symbolic indexes that may agree; one failing call per function (the sibling that verifies is the twin's)
// Pre-registered from record 0064 items 13 (Three dimensions: the call positions) and 7 and 8 (the pairing rows), audit round A1 finding 3 (c), before any run: permission at each call
#include <cerastes.h>

void row_and_mat(int *p, int a[][3])
    CERASTES_REQUIRES(cerastes_owns_range(p, 3) && cerastes_owns_range(a, 2))
    CERASTES_ENSURES(cerastes_owns_range(p, 3) && cerastes_owns_range(a, 2) && p[0] == 1 && a[0][0] == 2)
{
  p[0] = 1;
  a[0][0] = 2;
}

int alone(void)
{
  int c[2][2][3] = {};
  row_and_mat(c[1][1], c[1]);  // <- here
  return c[0][0][0];
}

int symbolic(int i, int j, int k, int m)
    CERASTES_REQUIRES(0 <= i && i < 2 && 0 <= j && j < 2 && 0 <= k && k < 2 && 0 <= m && m < 2)
{
  int c[2][2][3] = {};
  row_and_mat(c[i][j], c[k]);  // <- here
  return c[0][0][0];
}
