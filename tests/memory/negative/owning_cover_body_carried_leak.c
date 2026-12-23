// expect: error leak @ L24
// mode: c23, c++20
// twin: tests/memory/owning_cover_body_carried.c
// Pins: the field holds a fresh block where the cover is false: a carried closure stays dropped from the postcondition and the leak row, so the block is reported (record 0055's false alarm, kept: fail closed)
// Pre-registered from record 0055 item 3, "Amended by S16" (question 727) before any run with the rule: leak at the closing brace, on the frozen base and under the rule alike
#include <cerastes.h>
#include <stdlib.h>

struct box {
  int *q CERASTES_OWNING;
};

struct box *make(CERASTES_OWNING struct box *p, struct box *o)
    CERASTES_REQUIRES(o != NULL && cerastes_owns(*o))
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  (void)p;
  free(o->q);
  o->q = (int *)malloc(sizeof(int));
  if (o->q != NULL) {
    *o->q = 1;
  }
  return o;
}  // <- here
