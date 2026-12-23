// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: an owning struct box * parameter carries the block of its owning field, so the closure of *r is still dropped from the postcondition; where the result is another structure the body proves it at the return, and where it is the parameter no row asks for it
// Pre-registered from record 0055 item 3, "Amended by S16" (question 727) before any run with the rule: verified in both modes, on the frozen base and under the rule alike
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
  o->q = NULL;
  return o;
}

struct box *same(CERASTES_OWNING struct box *p)
    CERASTES_REQUIRES(p != NULL)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  return p;
}
