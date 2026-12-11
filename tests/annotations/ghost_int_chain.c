// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 items 13 (b) and 15: two integer ghost locals, one initialized from the other, and a ghost assignment to a ghost local from an expression over the other (`a = b + 1`)
// Pre-registered from record 0074 (Part G), before any run: verifies in both modes (twin: negative/ghost_assign_dropped.c)
#include <cerastes.h>
#include <stddef.h>

int chain(int x)
    CERASTES_REQUIRES(0 <= x && x < 100)
    CERASTES_ENSURES(r, r == x + 2)
{
  CERASTES_GHOST(int a = x);
  CERASTES_GHOST(int b = a + 1);
  CERASTES_GHOST(a = b + 1);
  CERASTES_CHECK(a == x + 2 && b == x + 1);
  return x + 2;
}
