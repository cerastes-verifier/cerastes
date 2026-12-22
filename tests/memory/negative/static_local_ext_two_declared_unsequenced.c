// expect: error unsequenced @ L19
// mode: c23, c++20
// twin: tests/memory/static_local_ext_two_declared.c
// Pins: record 0076 item 8, 0041 item 12: two calls of one declared-only function in one expression both hold the `static` local of an exported function
#include <cerastes.h>

int peek(void)
    CERASTES_ENSURES(true);

int g(int x)
{
  static int n = 0;
  n = x;
  return n < 0;
}

int use(void)
{
  return peek() < peek();  // <- here
}
