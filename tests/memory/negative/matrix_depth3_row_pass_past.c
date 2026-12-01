// expect: error permission @ L19
// mode: c23, c++20
// twin: tests/memory/matrix_depth3_row_pass.c
// Pins: 0064 item 13 (Three dimensions) and items 5 and 8: the callee owns three cells and the row c[i][j] of the cube int c[2][2][2] has two: the shape row of the call fails at the call (permission), as a one-dimensional range past its array does (range_call_too_many.c) and a matrix row past its row does (matrix_row_pass_past.c), and the path ends
// Pre-registered from record 0064 item 13 (Three dimensions) and items 5 and 8, before any run: permission at the call
#include <cerastes.h>

void setrow(int *q)
    CERASTES_REQUIRES(cerastes_owns_range(q, 3))
    CERASTES_ENSURES(cerastes_owns_range(q, 3))
{
  q[0] = 1;
}

int use(int i, int j)
    CERASTES_REQUIRES(0 <= i && i < 2 && 0 <= j && j < 2)
{
  int c[2][2][2] = {};
  setrow(c[i][j]);  // <- here
  return c[i][j][1];
}
