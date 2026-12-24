// expect: error postcondition @ L22
// mode: c23, c++20
// twin: tests/memory/loop_return_frame_for_switch.c
// Pins: the second `return` of the `switch` gives 11, past the `ensures` bound 10
// Pre-registered from record 0038 "Amended by S12" item 7a (plan S12, Part T), before the lowering changes: one error, postcondition, at the marked line
#include <cerastes.h>
#include <stdlib.h>

int probe(int *q, int n)
    CERASTES_REQUIRES(cerastes_owns_block(q) && 0 <= n && n <= 10)
    CERASTES_ENSURES(r, cerastes_owns_block(q) && 0 <= r && r <= 10)
{
  (void)q;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  for (i = 0; i < n; i++) {
    switch (i) {
      case 3:
        return 3;
      case 5:
        return 11;  // <- here
      default:
        break;
    }
  }
  return 0;
}
