// expect: error permission @ L22
// mode: c23, c++20
// twin: tests/memory/owning_cover_body_static_carried.c
// Pins: the field is left pointing to the freed block (o->q = NULL dropped): the return row of the dropped closure, under the negation of a static carrier, is the only row that sees it
// Pre-registered from record 0055 item 3, "Amended by S16" (question 727) before any run of this file: permission at the return of the other pointer; on the frozen base predicted verified (the wrong verdict). Corrected after the first run (question 160): the first draft freed o->q only after the branch that returns &s, so that path leaked o's block (leak, also on the frozen base); the free now stands above the branch
#include <cerastes.h>
#include <stdlib.h>

struct box {
  int *q CERASTES_OWNING;
};

struct box *make(int k, struct box *o)
    CERASTES_REQUIRES(o != NULL && cerastes_owns(*o))
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static struct box s;
  free(o->q);
  if (k != 0) {
    return &s;
  }
  return o;  // <- here
}
