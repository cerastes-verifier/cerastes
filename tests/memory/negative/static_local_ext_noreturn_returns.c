// expect: error check @ L18
// mode: c23, c++20
// twin: tests/memory/static_local_ext_noreturn.c
// Pins: record 0076 item 8: the same function without `noreturn` returns, after possibly calling the exported owner
#include <cerastes.h>

void die(void)
    CERASTES_ENSURES(true);

int g(int x)
{
  static int n = 0;
  n = x;
  if (x > 0)
  {
    die();
  }
  CERASTES_CHECK(n == x);  // <- here
  return n;
}
