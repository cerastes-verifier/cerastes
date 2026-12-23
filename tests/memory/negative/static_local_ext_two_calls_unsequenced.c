// expect: error unsequenced @ L19
// mode: c23, c++20
// twin: tests/memory/static_local_ext_two_calls.c
// Pins: record 0076 item 8, 0041 item 12: `fire() < g(x)` is two memory calls on the cell of the `static` local that C does not order
#include <cerastes.h>

int fire(void)
    CERASTES_ENSURES(r, r == 0);

int g(int x)
{
  static int n = 0;
  n = x;
  return n < 0;
}

int use(int x)
{
  return fire() < g(x);  // <- here
}
