// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0064 items 13 (Three dimensions: loops) and 10 (audit round A1 finding 3 (d)): a loop that writes a cell of one cube c[2][2][3] by name keeps the values of a cell of ANOTHER cube (the reach is the written cube's); the same loop with a callee that owns a matrix of the written cube does NOT verify (check at the claim: a fail-closed limit measured on j1, listed in test-mutator report 6, the function is not in this file)
// Pre-registered from record 0064 items 13 and 10, audit round A1 finding 3 (d), before any run: verifies
#include <cerastes.h>

int other_cube_by_name(void)
{
  int c[2][2][3] = {};
  int d[2][2][3] = {};
  int i = 0;
  d[1][1][2] = 4;
  CERASTES_INVARIANT(0 <= i && i <= 2)
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    c[0][i][0] = 5;
    i = i + 1;
  }
  CERASTES_CHECK(d[1][1][2] == 4 && d[0][0][0] == 0);
  return d[0][1][2] + c[0][0][1] * 0;
}
