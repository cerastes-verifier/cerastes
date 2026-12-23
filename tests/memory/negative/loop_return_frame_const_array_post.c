// expect: error postcondition @ L22
// mode: c23, c++20
// twin: tests/memory/loop_return_frame_const_array.c
// Pins: the index returned from inside the loop may be past the `ensures` bound 1
// Pre-registered from record 0038 "Amended by S12" item 7a (plan S12, Part T), before the lowering changes: one error, postcondition, at the marked line
#include <cerastes.h>
#include <stdlib.h>

static const int K[4] = {3, 1, 4, 1};

int probe(int *q, int n)
    CERASTES_REQUIRES(cerastes_owns_block(q) && 0 <= n && n <= 4)
    CERASTES_ENSURES(r, cerastes_owns_block(q) && 0 <= r && r <= 1)
{
  (void)q;
  const int w[2] = {1, 2};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (K[i] == 4 && w[1] == 2) {
      return i;  // <- here
    }
    i++;
  }
  return 0;
}
