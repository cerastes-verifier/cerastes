// expect: error uninitialized @ L18
// mode: c23, c++20
// twin: tests/memory/matrix_depth3_loop.c
// Pins: 0064 items 13 (Three dimensions) and 10: the cube int c[2][2][2] has no initializer and the loop writes only c[0][i][0]; the cells it did not write were uninitialized at the entry, so the loop's automatic invariant does not keep their flags and the read of c[1][1][1] after it is `uninitialized` (the twin, whose cube is initialized, reads the same cell)
// Pre-registered from record 0064 items 13 and 10, before any run: the one error
#include <cerastes.h>

int f(void)
{
  int c[2][2][2];
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2)
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    c[0][i][0] = i;
    i = i + 1;
  }
  return c[1][1][1];  // <- here
}
