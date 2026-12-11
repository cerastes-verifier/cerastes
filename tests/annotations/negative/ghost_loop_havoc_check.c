// expect: error check @ L22
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/ghost_int_in_loop.c
// Pins: 0074 item 15 (the loop's havoc of a ghost assignment): a loop assigns a ghost local (`steps = steps + 1`) under an invariant that bounds it only (`0 <= steps && steps <= i`); after the loop `steps` is any value in the bound, so `steps == 0` fails at the `check`. If the encoder left the ghost assignment out of the loop's write set, `steps` would stay 0 across the loop and the `check` would verify
// Pre-registered from the Task 3 mutation lane (dropping the ghost assignment from the loop body of ghost_loop_weak_invariant.c left its error unchanged: its `check` fails with or without the havoc), before any run: one error, `check` at the marked line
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
  CERASTES_CHECK(steps == 0);  // <- here
  return i;
}
