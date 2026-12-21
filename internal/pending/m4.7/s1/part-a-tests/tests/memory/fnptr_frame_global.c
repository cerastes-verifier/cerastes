// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 5, 6: a mutable global the caller owns is unchanged by a call through a plain type
// Pre-registered from record 0076 (draft of 2026-12-21), before any run
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

static int g = 0;

int keep(void (*op)(void))
    CERASTES_REQUIRES(op != NULL && cerastes_owns(g))
    CERASTES_ENSURES(r, cerastes_owns(g) && g == 3 && r == 3)
{
  g = 3;
  op();
  return g;
}
