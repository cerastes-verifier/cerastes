// expect: error check @ L22
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/ghost_int_in_loop.c
// Pins: 0074 item 15 (a ghost assignment in a loop is a write of that loop): the invariant is weakened from `steps == i` to `0 <= steps && steps <= i` (so the ghost assignment's own overflow row still holds): the loop's havoc of `steps` leaves only the bounds and the `check` after the loop fails
// Pre-registered from record 0074 (Part G), before any run: one error, `check` at the `check` line after the loop; the first run may correct an expect line by hand (question 160) with the reason written in this header
#include <cerastes.h>
#include <stddef.h>

int count_up(int n)
    CERASTES_REQUIRES(0 <= n && n < 1000)
    CERASTES_ENSURES(r, r == n)
{
  int i = 0;
  CERASTES_GHOST(int steps = 0);
  CERASTES_INVARIANT(0 <= i && i <= n && 0 <= steps && steps <= i)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    CERASTES_GHOST(steps = steps + 1);
    i = i + 1;
  }
  CERASTES_CHECK(steps == n);  // <- here
  return i;
}
