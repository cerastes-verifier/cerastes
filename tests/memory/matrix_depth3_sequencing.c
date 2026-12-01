// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0064 items 13 (Three dimensions: "Sequencing keys ... hold EVERY index of the path") and 11: the object keys of a cube carry all three index steps, so c[0][0][0] = c[1][1][1]++ (two constant cells), c[0][0][0] = c[0][0][1]++ (two cells that differ in the third index only), c[i][j][l] = c[k][m][n]++ under (i != k || j != m || l != n) and c[i][j][l] = c[i][j][m]++ under l != m (symbolic cells of one row that differ in the third index) are sequenced enough
// Pre-registered from record 0064 items 13 and 11, before any run: verifies
#include <cerastes.h>

int consts(void)
    CERASTES_ENSURES(r, r == 5)
{
  int c[2][3][4] = {{{1, 2}}, {{7}, {4, 5, 6}}};
  c[0][0][0] = c[1][1][1]++;
  CERASTES_CHECK(c[0][0][0] == 5 && c[1][1][1] == 6);
  return c[0][0][0];
}

int third_const(void)
    CERASTES_ENSURES(r, r == 2)
{
  int c[2][3][4] = {{{1, 2}}, {{7}, {4, 5, 6}}};
  c[0][0][0] = c[0][0][1]++;
  CERASTES_CHECK(c[0][0][0] == 2 && c[0][0][1] == 3);
  return c[0][0][0];
}

int cells(int i, int j, int l, int k, int m, int n)
    CERASTES_REQUIRES(0 <= i && i < 2 && 0 <= j && j < 3 && 0 <= l && l < 4 && 0 <= k && k < 2 && 0 <= m && m < 3 && 0 <= n && n < 4 && (i != k || j != m || l != n))
    CERASTES_ENSURES(r, r == 0)
{
  int c[2][3][4] = {};
  int old = c[k][m][n];
  c[i][j][l] = c[k][m][n]++;
  CERASTES_CHECK(c[i][j][l] == old && c[k][m][n] == old + 1);
  return c[i][j][l] - old;
}

int third(int i, int j, int l, int m)
    CERASTES_REQUIRES(0 <= i && i < 2 && 0 <= j && j < 3 && 0 <= l && l < 4 && 0 <= m && m < 4 && l != m)
    CERASTES_ENSURES(r, r == 0)
{
  int c[2][3][4] = {};
  int old = c[i][j][m];
  c[i][j][l] = c[i][j][m]++;
  CERASTES_CHECK(c[i][j][l] == old && c[i][j][m] == old + 1);
  return c[i][j][l] - old;
}
