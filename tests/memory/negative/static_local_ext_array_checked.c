// expect: error check @ L15
// mode: c23, c++20
// twin: tests/memory/static_local_ext_array.c
// Pins: record 0076 item 8: a `static` array of an exported function is unknown after a declared-only function
#include <cerastes.h>

void fire(void)
    CERASTES_ENSURES(true);

int owner(int x)
{
  static int a[2] = {0, 0};
  a[1] = x;
  fire();
  CERASTES_CHECK(a[1] == x);  // <- here
  return a[1];
}
