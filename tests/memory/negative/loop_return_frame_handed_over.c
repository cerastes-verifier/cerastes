// expect: error permission @ L23
// mode: c23, c++20
// twin: tests/memory/loop_return_frame_block_param.c
// Pins: the call in the `return` inside the loop takes the block and does not give it back, so the `ensures` cannot hand it back
// Pre-registered from record 0038 "Amended by S12" item 7a and Audit A's finding 3, after the lowering changed, before this file's first run: one error, permission, at the marked line
#include <cerastes.h>
#include <stdlib.h>

int take(int *x)
    CERASTES_REQUIRES(cerastes_owns_block(x))
    CERASTES_ENSURES(r, r == 1);

int probe(int *q, int n)
    CERASTES_REQUIRES(cerastes_owns_block(q) && 0 <= n && n <= 10)
    CERASTES_ENSURES(r, cerastes_owns_block(q) && 0 <= r && r <= 10)
{
  int *p = q;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (i == 3) {
      return take(p);  // <- here
    }
    i++;
  }
  return 0;
}
