// expect: error permission @ L23
// mode: c23, c++20
// twin: tests/memory/loop_return_frame_block_param.c
// Pins: the block `*pp` is freed in an earlier iteration of the loop, which nulls `*pp` and holds it in its invariant (`*pp == NULL || cerastes_owns_block(*pp)`): the `return` inside the loop, after the loops' join, cannot give the block back (`n > 5` and `i <= 5`, so the loop only leaves at that `return`: no other return fails)
// Pre-registered from record 0038 "Amended by S12" item 7a and Audit A's finding 3, after the lowering changed, before this file's first run: one error, permission, at the marked line [Rewritten after its first runs: the lint refuses the back-edge leak row of an invariant that guards a block atom by a scalar flag (the first shape, `freed == 1 || cerastes_owns_block(q)`), so the block is held through `*pp`, nulled on the free; the same cause and error.]
#include <cerastes.h>
#include <stdlib.h>

int probe(int **pp, int n)
    CERASTES_REQUIRES(cerastes_owns(*pp) && cerastes_owns_block(*pp) && 6 <= n && n <= 10)
    CERASTES_ENSURES(r, cerastes_owns(*pp) && cerastes_owns_block(*pp) && 0 <= r && r <= 10)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 5 && i <= n)
  CERASTES_INVARIANT(cerastes_owns(*pp) && (*pp == NULL || cerastes_owns_block(*pp)))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (i == 2) {
      free(*pp);
      *pp = NULL;
    }
    if (i == 5) {
      return i;  // <- here
    }
    i++;
  }
  return 0;
}
