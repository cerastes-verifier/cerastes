// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 items 13 (b), 15 and 18: an integer ghost local keeps the value a real local had (`before = y`), the real local changes, and a later `check` relates them; the macro form
// Pre-registered from record 0074 (Part G), before any run: verifies in both modes (twins: negative/ghost_check_wrong_constant.c, ghost_check_snapshot_follows.c, ghost_init_overflow.c, ghost_goto_past_local.c, ghost_switch_past_local.c)
#include <cerastes.h>
#include <stddef.h>

int bump(int x)
    CERASTES_REQUIRES(-100 < x && x < 100)
    CERASTES_ENSURES(r, r == x + 5)
{
  int y = x;
  CERASTES_GHOST(int before = y);
  y = y + 5;
  CERASTES_CHECK(y == before + 5);
  return y;
}
