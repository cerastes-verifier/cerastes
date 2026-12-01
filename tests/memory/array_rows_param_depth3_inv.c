// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a loop over a row parameter's matrices whose invariant reads a cell a[e][e2][e3] and a measure that reads one: the cell is kept while other cells are written, and another range's cell is kept
// Pre-registered from record 0064 item 10 (loops: reads of a cell in an invariant and a measure) and item 13 (Three dimensions) and from audit round A3's measured output of l1/l1b_inv.c (verified in both modes, snapshot c260a8b0), before any run on the joined build j3: verified.
#include <cerastes.h>

int ok_inv_reads(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && n > 1 && a[1][1][2] == 5)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && r == 5)
{
  (void)n;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && a[1][1][2] == 5)
  CERASTES_DECREASES(3 - i)
  while (i < 3)
  {
    i = i + 1;
  }
  return a[1][1][2];
}

int ok_inv_owns_other_written(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 1 && a[1][1][2] == 5)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && r == 5)
{
  (void)n;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && a[1][1][2] == 5)
  CERASTES_DECREASES(3 - i)
  while (i < 3)
  {
    a[1][1][1] = i;
    a[0][1][2] = i;
    a[1][0][2] = i;
    i = i + 1;
  }
  return a[1][1][2];
}

int ok_measure(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 1 && a[1][1][2] >= 0)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && r == 0)
{
  (void)n;
  CERASTES_INVARIANT(a[1][1][2] >= 0)
  CERASTES_DECREASES(a[1][1][2])
  while (a[1][1][2] > 0)
  {
    a[1][1][2] = a[1][1][2] - 1;
  }
  return a[1][1][2];
}
