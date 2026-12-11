// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 item 15: a ghost assignment in a loop is a write of that loop: the invariant states it (`steps == i`), the `check` after the loop uses it
// Pre-registered from record 0074 (Part G), before any run: verifies in both modes (twins: negative/ghost_loop_weak_invariant.c, ghost_loop_no_increment.c)
#include <cerastes.h>
#include <stddef.h>

int count_up(int n)
    CERASTES_REQUIRES(0 <= n && n < 1000)
    CERASTES_ENSURES(r, r == n)
{
  int i = 0;
  CERASTES_GHOST(int steps = 0);
  CERASTES_INVARIANT(0 <= i && i <= n && steps == i)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    CERASTES_GHOST(steps = steps + 1);
    i = i + 1;
  }
  CERASTES_CHECK(steps == n);
  return i;
}
