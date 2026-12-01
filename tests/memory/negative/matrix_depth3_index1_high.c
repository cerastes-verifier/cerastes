// expect: error out-of-bounds @ L13
// mode: c23, c++20
// twin: tests/memory/matrix_depth3.c
// Pins: 0064 item 13 (Three dimensions: the rows) and item 5: c[i][j][l] with i == 2 reaches no matrix of a two-matrix cube: out-of-bounds at the first access (the first bound row precedes the second, the third and the cell's: "whose first index may be outside c"), and nothing else is reported on the path
// Pre-registered from record 0064 item 13 (Three dimensions: one bound row per index step, each before the access), before any run: the one error
#include <cerastes.h>

int cube(int i, int j, int l)
    CERASTES_REQUIRES(0 <= i && i <= 2 && 0 <= j && j < 3 && 0 <= l && l < 4)
    CERASTES_ENSURES(r, r == 5)
{
  int c[2][3][4];
  c[i][j][l] = 5;  // <- here
  return c[i][j][l];
}
