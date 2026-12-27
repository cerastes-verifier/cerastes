// expect: error permission @ L19
// mode: c23, c++20
// twin: tests/memory/matrix_depth3_matrix_pass.c
// Pins: 0064 item 13 (Three dimensions) and items 7 and 8: the callee owns three rows and the matrix c[i] of the cube int c[2][2][2] has two: the first marked row, of the cells, fails at the call (permission) (record 0081 item 4, order D: the marked rows of an owned range of structures, rows or matrices stand before its shape row), one row too many, and the path ends
// Pre-registered from record 0064 item 13 (Three dimensions) and items 7 and 8, before any run: permission at the call
#include <cerastes.h>

void fill(int a[][2])
    CERASTES_REQUIRES(cerastes_owns_range(a, 3))
    CERASTES_ENSURES(cerastes_owns_range(a, 3))
{
  a[0][0] = 1;
}

int use(int i)
    CERASTES_REQUIRES(0 <= i && i < 2)
{
  int c[2][2][2] = {};
  fill(c[i]);  // <- here
  return c[i][0][0];
}
