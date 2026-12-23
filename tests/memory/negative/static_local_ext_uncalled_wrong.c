// expect: error check @ L14
// mode: c23, c++20
// twin: tests/memory/static_local_ext_uncalled.c
// Pins: record 0076 item 8: beside the unused declaration a wrong `check` of the `static` local is reported
#include <cerastes.h>

void fire(void)
    CERASTES_ENSURES(true);

int g(int x)
{
  static int n = 0;
  n = x;
  CERASTES_CHECK(n == 0);  // <- here
  return n;
}
