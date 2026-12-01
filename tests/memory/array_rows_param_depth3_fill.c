// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: the fill of the matrices of a row parameter by three nested loops (matrix, row, cell) with their invariants and measures
// Pre-registered from record 0064 item 10 (loops) and item 13 (Three dimensions: the fill loop over matrices) and from audit round A3's measured output of l1/l1a_fill.c (verified in both modes, snapshot c260a8b0), before any run on the joined build j3: verified.
#include <cerastes.h>

int ok_fill(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 0)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && r == 0)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n)
  {
    int j = 0;
    CERASTES_INVARIANT(0 <= j && j <= 2 && 0 <= i && i < n)
    CERASTES_DECREASES(2 - j)
    while (j < 2)
    {
      int l = 0;
      CERASTES_INVARIANT(0 <= l && l <= 3 && 0 <= j && j < 2 && 0 <= i && i < n)
      CERASTES_DECREASES(3 - l)
      while (l < 3)
      {
        a[i][j][l] = 0;
        l = l + 1;
      }
      j = j + 1;
    }
    i = i + 1;
  }
  return 0;
}
