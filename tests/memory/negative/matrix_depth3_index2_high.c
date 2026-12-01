// expect: error out-of-bounds @ L13
// mode: c23, c++20
// twin: tests/memory/matrix_depth3.c
// Pins: 0064 item 13 (Three dimensions: the rows) and item 5: c[i][j][l] with j == 3 reaches no row of the three-row matrix c[i] although the cube has i's matrix: out-of-bounds at the first access (the second bound row, against the matrix's own length: "whose second index may be outside c[i]"), and nothing else is reported on the path
// Pre-registered from record 0064 item 13 (Three dimensions: one bound row per index step, each against the length of its own block), before any run: the one error
#include <cerastes.h>

int cube(int i, int j, int l)
    CERASTES_REQUIRES(0 <= i && i < 2 && 0 <= j && j <= 3 && 0 <= l && l < 4)
    CERASTES_ENSURES(r, r == 5)
{
  int c[2][3][4];
  c[i][j][l] = 5;  // <- here
  return c[i][j][l];
}
