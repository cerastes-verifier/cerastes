// expect: error permission @ L19
// mode: c23, c++20
// twin: tests/memory/owning_cover_body_carried.c
// Pins: the field is left pointing to the freed block (o->q = NULL dropped): the return row of the dropped closure, under the negation of the cover, is the only row that sees it
// Pre-registered from record 0055 item 3, "Amended by S16" (question 727) before any run with the rule: permission at the return; on the frozen base verified (a wrong verdict)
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
  return o;  // <- here
}
