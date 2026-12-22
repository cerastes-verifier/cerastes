// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a body that returns, where the cover is false, a cell that holds a fresh block: the block is the caller's by the contract
// Pre-registered from record 0055 item 3, "Amended by S16" (question 727) before any run with the rule: verified in both modes; on the frozen base leak (a false alarm)
#include <cerastes.h>
#include <stdlib.h>

static int *g;

int **make(CERASTES_OWNING int **p)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
    CERASTES_ENSURES(r, *r == NULL || cerastes_owns_block(*r))
{
  (void)p;
  g = (int *)malloc(sizeof(int));
  if (g != NULL) {
    *g = 1;
  }
  return &g;
}
