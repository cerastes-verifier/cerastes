// expect: error permission @ L29
// mode: c23, c++20
// twin: tests/memory/owning_cover_body_static_carried.c
// Pins: the field receives the block of h, which the contract hands back as h: where the result is not the static, r->q and h are two owners of one block, and the apartness row of the dropped closure is the only row that sees it
// Written for Commit 1m after the mutation run of record 0055 item 3, "Amended by S16" (question 727): no other test of S16 notices that row dropped, and the program verifies without it
#include <cerastes.h>
#include <stdlib.h>

struct box {
  int *q CERASTES_OWNING;
};

static int *h;

struct box *make(int k, struct box *o)
    CERASTES_REQUIRES(o != NULL && cerastes_owns(*o))
    CERASTES_REQUIRES(cerastes_owns(h))
    CERASTES_REQUIRES(h == NULL || cerastes_owns_block(h))
    CERASTES_ENSURES(cerastes_owns(h))
    CERASTES_ENSURES(h == NULL || cerastes_owns_block(h))
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static struct box s;
  free(o->q);
  o->q = h;
  if (k != 0) {
    return &s;
  }
  return o;  // <- here
}
