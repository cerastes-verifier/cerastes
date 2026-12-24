// expect: error postcondition @ L20
// mode: c23, c++20
// twin: tests/memory/loop_return_frame_do_once.c
// Pins: the value 3 returned from the `do { } while (0)` inside the loop is past the `ensures` bound 2
// Pre-registered from record 0038 "Amended by S12" item 7a (plan S12, Part T), before the lowering changes: one error, postcondition, at the marked line
#include <cerastes.h>
#include <stdlib.h>

int probe(int *q, int n)
    CERASTES_REQUIRES(cerastes_owns_block(q) && 0 <= n && n <= 10)
    CERASTES_ENSURES(r, cerastes_owns_block(q) && 0 <= r && r <= 2)
{
  (void)q;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    do {
      if (i == 3) {
        return i;  // <- here
      }
    } while (0);
    i++;
  }
  return 0;
}
