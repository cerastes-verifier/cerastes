// expect: error permission @ L19
// mode: c23, c++20
// twin: tests/memory/loop_return_frame_block_param.c
// Pins: the block is freed before the loop, so the `return` inside the loop cannot give it back (the function ends with `abort()` after the loop, so no other return fails)
// Pre-registered from record 0038 "Amended by S12" item 7a (plan S12, Part T), before the lowering changes: one error, permission, at the marked line
#include <cerastes.h>
#include <stdlib.h>

int probe(int *q, int n)
    CERASTES_REQUIRES(cerastes_owns_block(q) && 0 <= n && n <= 10)
    CERASTES_ENSURES(r, cerastes_owns_block(q) && 0 <= r && r <= 10)
{
  free(q);
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (i == 3) {
      return i;  // <- here
    }
    i++;
  }
  abort();
}
