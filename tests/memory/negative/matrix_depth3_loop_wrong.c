// expect: error postcondition @ L35
// mode: c23, c++20
// twin: tests/memory/matrix_depth3_loop.c
// Pins: 0064 items 13 (Three dimensions) and 10: the nested sum of a zero cube int c[2][2][2] is zero and the loops' own conjuncts are checked and hold, so the postcondition r == 1 fails at the return: one error, and none inside the loops
// Pre-registered from record 0064 items 13 and 10, before any run: the one error
#include <cerastes.h>

int sum(void)
    CERASTES_ENSURES(r, r == 1)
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
  return s;  // <- here
}
