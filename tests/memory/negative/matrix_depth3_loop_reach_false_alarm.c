// expect: error check @ L27
// mode: c23, c++20
// twin: tests/memory/matrix_depth3_loop_reach.c
// Pins: 0064 item 13 (Three dimensions) and item 10: a PIN OF A FALSE ALARM, record 0064 item 10's reach by field: after a loop whose body passes the matrix c[i] to a callee that owns a matrix (wmat2(c[i])), a claim about ANOTHER cube, d[1][1][2] == 4, is TRUE in C and the check FAILS (fail closed: the reach rule does not keep another cube across a loop whose body calls a callee that owns a matrix of the written cube); the day the rule is refined this file is flipped, not weakened
// Pre-registered from record 0064 item 10 (the reach rule) as measured by the test-mutator on the joined build j1 (build/m4.5e1e2e/lint3/removed_other_cube_by_callee.c): the registered row is the check, before any run: each marked line is the error of its function (a line with two categories has both)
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
  CERASTES_CHECK(d[1][1][2] == 4);  // <- here
  return d[0][1][2] + c[0][0][1] * 0;
}
