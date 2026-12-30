// expect: error check @ L26
// mode: c23, c++20
// twin: tests/memory/loop_keep_call_arguments.c
// Pins: record 0085 item 5: a row of a local matrix as the argument writes that matrix
#include <cerastes.h>
#include <stddef.h>

void wm(int a[][3])
    CERASTES_REQUIRES(cerastes_owns_range(a, 2))
    CERASTES_ENSURES(cerastes_owns_range(a, 2))
{
  a[1][2] = 9;
}

int f(void)
{
  int c[2][2][3] = {};
  c[1][1][2] = 4;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2)
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    wm(c[i]);
    i = i + 1;
  }
  CERASTES_CHECK(c[1][1][2] == 4);  // <- here
  return c[0][0][1] * 0;
}

int main(void)
{
  return f();
}
