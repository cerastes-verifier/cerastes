// expect: error check @ L26
// mode: c23, c++20
// twin: tests/memory/matrix_depth3_loop_reach_keep.c
// Pins: record 0085 item 5: the callee is given a row of the cube the check asks about
#include <cerastes.h>

void wmat2(int a[][3])
    CERASTES_REQUIRES(cerastes_owns_range(a, 2))
    CERASTES_ENSURES(cerastes_owns_range(a, 2))
{
  a[1][2] = 9;
}

int other_cube_by_callee(void)
{
  int c[2][2][3] = {};
  int d[2][2][3] = {};
  int i = 0;
  d[1][1][2] = 4;
  CERASTES_INVARIANT(0 <= i && i <= 2)
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    wmat2(d[i]);
    i = i + 1;
  }
  CERASTES_CHECK(d[1][1][2] == 4);  // <- here
  return d[0][1][2] + c[0][0][1] * 0;
}
