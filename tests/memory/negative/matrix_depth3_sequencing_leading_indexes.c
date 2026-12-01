// expect: error unsequenced @ L13
// expect: error unsequenced @ L21
// mode: c23, c++20
// twin: tests/memory/matrix_depth3_sequencing_leading_indexes.c
// Pins: 0064 items 13 (Three dimensions) and 11 (audit round A1 finding 3 (e)): the write to c[i][j][l] and the increment of c[k][j][l] (the FIRST index differs) and of c[i][m][l] (the SECOND differs) may reach one cell of the cube c[2][2][3]: the path-precise row fails at each line (the existing twin differs in the third index only); one failing line per function
// Pre-registered from record 0064 items 13 and 11, audit round A1 finding 3 (e), before any run: unsequenced at each line
#include <cerastes.h>

int first(int i, int k, int j, int l)
    CERASTES_REQUIRES(0 <= i && i < 2 && 0 <= k && k < 2 && 0 <= j && j < 2 && 0 <= l && l < 3)
{
  int c[2][2][3] = {};
  c[i][j][l] = c[k][j][l]++;  // <- here
  return 0;
}

int second(int i, int j, int m, int l)
    CERASTES_REQUIRES(0 <= i && i < 2 && 0 <= j && j < 2 && 0 <= m && m < 2 && 0 <= l && l < 3)
{
  int c[2][2][3] = {};
  c[i][j][l] = c[i][m][l]++;  // <- here
  return 0;
}
