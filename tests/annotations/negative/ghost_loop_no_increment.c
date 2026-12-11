// expect: error invariant-preserved @ L16
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/ghost_int_in_loop.c
// Pins: 0074 item 15: the invariant states `steps == i` but the body leaves the ghost assignment out: the invariant is not preserved (one error at the invariant's line; the `check` after the loop follows from the invariant and holds)
// Pre-registered from record 0074 (Part G), before any run: one error, `invariant-preserved` at the invariant line; the first run may correct an expect line by hand (question 160) with the reason written in this header
#include <cerastes.h>
#include <stddef.h>

int count_up(int n)
    CERASTES_REQUIRES(0 <= n && n < 1000)
    CERASTES_ENSURES(r, r == n)
{
  int i = 0;
  CERASTES_GHOST(int steps = 0);
  CERASTES_INVARIANT(0 <= i && i <= n && steps == i)  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    i = i + 1;
  }
  CERASTES_CHECK(steps == n);
  return i;
}
