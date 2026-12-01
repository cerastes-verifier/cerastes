// expect: error out-of-bounds @ L13
// mode: c23, c++20
// twin: tests/memory/matrix_depth3.c
// Pins: 0064 items 2 and 5: the third index of c[i][j][l] equal to 4 reaches no cell of the four-cell row c[i][j]: out-of-bounds at the first access (the third bound row, against the innermost row's own length), and nothing else is reported on the path
// Pre-registered from record 0064 items 2 and 5 (Part E), before any run: the one error
#include <cerastes.h>

int cube(int i, int j, int l)
    CERASTES_REQUIRES(0 <= i && i < 2 && 0 <= j && j < 3 && 0 <= l && l <= 4)
    CERASTES_ENSURES(r, r == 5)
{
  int c[2][3][4];
  c[i][j][l] = 5;  // <- here
  return c[i][j][l];
}
