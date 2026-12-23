// expect: error check @ L18
// mode: c23, c++20
// twin: tests/memory/static_local_ext_internal.c
// Pins: record 0076 item 8, question 717: the owner is exported, so a declared-only function may call it back by name: the `static` local is unknown after the call
#include <cerastes.h>

void fire(void)
    CERASTES_ENSURES(true);

int g(int x)
{
  static int n = 0;
  n = x;
  if (x > 0)
  {
    fire();
  }
  CERASTES_CHECK(n == x);  // <- here
  return n < x;
}
