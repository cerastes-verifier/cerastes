// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a row parameter with three different bounds (int a[][3][4]): set writes a[i][j][l] and get reads it; the cube c[2][3][4] after set(c, 2, 1, 2, 3, 9) has c[1][2][3] == 9 and get returns it
// Pre-registered from record 0064 item 13 (Three dimensions: pairwise distinct bounds: the cell of a[i][j][l] over int a[][3][4] is told apart by each index) and from audit round A3's measured output of x1/x16_distinct_bounds.c (verified in both modes, snapshot c260a8b0), before any run on the joined build j3: verified.
#include <cerastes.h>

int set(int a[][3][4], int n, int i, int j, int l, int v)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && 0 <= i && i < n && 0 <= j && j < 3 && 0 <= l && l < 4)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && a[i][j][l] == v && r == 0)
{
  (void)n;
  a[i][j][l] = v;
  return 0;
}

int get(int a[][3][4], int n, int i, int j, int l)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && 0 <= i && i < n && 0 <= j && j < 3 && 0 <= l && l < 4)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && r == a[i][j][l])
{
  (void)n;
  return a[i][j][l];
}

int ok_set_get(void)
    CERASTES_ENSURES(r, r == 9)
{
  int c[2][3][4] = {};
  set(c, 2, 1, 2, 3, 9);
  CERASTES_CHECK(c[1][2][3] == 9);
  return get(c, 2, 1, 2, 3);
}
