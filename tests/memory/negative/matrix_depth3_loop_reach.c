// expect: error check @ L27
// expect: error check @ L42
// expect: error check @ L56
// mode: c23, c++20
// twin: tests/memory/matrix_depth3_loop_reach.c
// Pins: 0064 items 13 (Three dimensions: loops) and 10 (audit round A1 finding 3 (d)): after a loop that writes a cell of the cube c[2][2][3] by name (c[0][i][0]), through a pointer to it (&c[1][0][2]) or through a callee that owns a matrix of it (wmat2(c[i])), the claim that the written cell still holds its old value fails (check): the loop's reach covers the cell; one claim per function, each false in C
// Pre-registered from record 0064 items 13 and 10, audit round A1 finding 3 (d), before any run: check at each claim
#include <cerastes.h>

void wmat2(int a[][3])
    CERASTES_REQUIRES(cerastes_owns_range(a, 2))
    CERASTES_ENSURES(cerastes_owns_range(a, 2))
{
  a[1][2] = 9;
}

int by_name(void)
{
  int c[2][2][3] = {};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2)
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    c[0][i][0] = 5;
    i = i + 1;
  }
  CERASTES_CHECK(c[0][0][0] == 0);  // <- here
  return c[0][1][1] * 0;
}

int by_pointer(void)
{
  int c[2][2][3] = {};
  int *p = &c[1][0][2];
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2)
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    *p = 5;
    i = i + 1;
  }
  CERASTES_CHECK(c[1][0][2] == 0);  // <- here
  return 0;
}

int by_callee(void)
{
  int c[2][2][3] = {};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2)
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    wmat2(c[i]);
    i = i + 1;
  }
  CERASTES_CHECK(c[1][1][2] == 0);  // <- here
  return 0;
}
