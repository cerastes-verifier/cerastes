// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0064 items 13 (Three dimensions) and 11 (audit round A1 finding 3 (e)): with i != k (the first index) or j != m (the second) the write to c[i][j][l] and the increment of the other cell are two cells of the cube c[2][2][3] and the expressions are sequenced for the rule
// Pre-registered from record 0064 items 13 and 11, audit round A1 finding 3 (e), before any run: verifies
#include <cerastes.h>

int first(int i, int k, int j, int l)
    CERASTES_REQUIRES(0 <= i && i < 2 && 0 <= k && k < 2 && 0 <= j && j < 2 && 0 <= l && l < 3 && i != k)
{
  int c[2][2][3] = {};
  c[i][j][l] = c[k][j][l]++;
  return 0;
}

int second(int i, int j, int m, int l)
    CERASTES_REQUIRES(0 <= i && i < 2 && 0 <= j && j < 2 && 0 <= m && m < 2 && 0 <= l && l < 3 && j != m)
{
  int c[2][2][3] = {};
  c[i][j][l] = c[i][m][l]++;
  return 0;
}
