// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0064 items 13 (Three dimensions: "loops") and 10: loops over a local cube int c[2][2][2] (the smallest cube that shows the rule: a loop over a fully initialized cube of 24 cells is slow). fill writes c[0][i][0] in a loop over an initialized cube (the loop carries the permission of every cell by three bound variables, the flags and the type's range, not the values) and reads a cell after it (initialized, its value times zero); sum reads every cell in three nested loops over a zero cube of eight cells, and the cells' values are kept because no loop writes the cube
// Pre-registered from record 0064 items 13 and 10 (Part E's loop rows carried one level deeper), before any run: verifies
#include <cerastes.h>

int fill(void)
    CERASTES_ENSURES(r, r == 2)
{
  int c[2][2][2] = {};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2)
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    c[0][i][0] = i;
    i = i + 1;
  }
  return i + c[1][1][1] * 0;
}

int sum(void)
    CERASTES_ENSURES(r, r == 0)
{
  int c[2][2][2] = {};
  int s = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2)
  CERASTES_INVARIANT(s == 0)
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    int j = 0;
    CERASTES_INVARIANT(0 <= j && j <= 2)
    CERASTES_INVARIANT(s == 0)
    CERASTES_DECREASES(2 - j)
    while (j < 2) {
      int l = 0;
      CERASTES_INVARIANT(0 <= l && l <= 2)
      CERASTES_INVARIANT(s == 0)
      CERASTES_DECREASES(2 - l)
      while (l < 2) {
        s = s + c[i][j][l];
        l = l + 1;
      }
      j = j + 1;
    }
    i = i + 1;
  }
  return s;
}
