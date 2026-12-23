// expect: error check @ L15
// mode: c23, c++20
// twin: tests/memory/static_local_ext_reached_internal.c
// Pins: record 0076 item 8, "each function's whole set": the owner has internal linkage, but an exported function reaches it, so the declared-only function takes its `static` local
#include <cerastes.h>

void fire(void)
    CERASTES_ENSURES(true);

static int store(int x)
{
  static int n = 0;
  n = x;
  fire();
  CERASTES_CHECK(n == x);  // <- here
  return n;
}

int keep(int x)
{
  return store(x);
}
