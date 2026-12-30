// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0085 item 5, rule C: a callee given a row of the local cube c keeps the cube d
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
    wmat2(c[i]);
    i = i + 1;
  }
  CERASTES_CHECK(d[1][1][2] == 4);
  return d[0][1][2] + c[0][0][1] * 0;
}
