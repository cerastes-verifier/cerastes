// expect: error check @ L15
// mode: c23, c++20
// twin: tests/memory/static_local_ext_main.c
// Pins: record 0076 item 8: the same body in an exported function: the `static` local is unknown after the call
#include <cerastes.h>

void fire(void)
    CERASTES_ENSURES(true);

int run(void)
{
  static int n = 0;
  n = 1;
  fire();
  CERASTES_CHECK(n == 1);  // <- here
  return n;
}
