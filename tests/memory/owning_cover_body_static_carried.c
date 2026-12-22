// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a static struct box carries the block of its owning field, so the closure of *r is still dropped from the postcondition; where the result is the static no return row asks for the block, and where it is another structure the body proves it at the return
// Pre-registered from record 0055 item 3, "Amended by S16" (question 727) before any run of this file: verified in both modes. Corrected after the first run (question 160): the first draft freed o->q only after the branch that returns &s, so that path leaked o's block (leak, also on the frozen base); the free now stands above the branch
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
  o->q = NULL;
  return o;
}
