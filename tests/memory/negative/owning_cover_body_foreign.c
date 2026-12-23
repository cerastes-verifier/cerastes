// expect: error permission @ L17
// mode: c23, c++20
// twin: tests/memory/owning_cover_body_fresh_block.c
// Pins: the allocation is dropped: the cell the body returns holds a pointer whose block it does not hold
// Pre-registered from record 0055 item 3, "Amended by S16" (question 727) before any run with the rule: permission at the return; on the frozen base verified (the premise of answer 781)
#include <cerastes.h>
#include <stdlib.h>

static int *g;

int **make(CERASTES_OWNING int **p)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
    CERASTES_ENSURES(r, *r == NULL || cerastes_owns_block(*r))
{
  (void)p;
  return &g;  // <- here
}
