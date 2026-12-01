// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: the bound rows of a row parameter whose row is a matrix (int a[][2][3]): a cell written and read at symbolic indexes inside the bounds, and the address of a cell formed and used through a pointer (a[1][0][1], a row decayed to a pointer)
// Pre-registered from record 0064 item 13 (Three dimensions: one bound row per index step, each against the length of its own block; one past the end only at the last index) and item 5 and from audit round A3's measured output of c2/c2b_bounds.c and e2e3/c03a_oob_first.c (verified in both modes, snapshot c260a8b0), before any run on the joined build j3: verified.
#include <cerastes.h>

int ok_rw(int a[][2][3], int n, int i, int j, int l)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && 0 <= i && i < n && 0 <= j && j < 2 && 0 <= l && l < 3)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && r == 4 && a[i][j][l] == 4)
{
  (void)n;
  a[i][j][l] = 4;
  return a[i][j][l];
}

int ok_cell_pointer(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 1)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && a[1][0][1] == 9 && r == 9)
{
  (void)n;
  int *q = &a[1][0][1];
  *q = 9;
  int *p = a[1][0];
  return p[1];
}
