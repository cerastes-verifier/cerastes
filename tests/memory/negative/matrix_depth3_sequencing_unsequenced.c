// expect: error unsequenced @ L12
// mode: c23, c++20
// twin: tests/memory/matrix_depth3_sequencing.c
// Pins: 0064 items 13 (Three dimensions) and 11: without l != m the write to c[i][j][l] and the increment of c[i][j][m] may reach one cell of one row: the two cells agree in the first two indexes and may agree in the third, so the path-precise row fails (a key that dropped the third index would take them for one cell always, and the twin's constant forms would be rejected)
// Pre-registered from record 0064 items 13 and 11, before any run: the one error
#include <cerastes.h>

int third(int i, int j, int l, int m)
    CERASTES_REQUIRES(0 <= i && i < 2 && 0 <= j && j < 3 && 0 <= l && l < 4 && 0 <= m && m < 4)
{
  int c[2][3][4] = {};
  c[i][j][l] = c[i][j][m]++;  // <- here
  return c[0][0][0];
}
