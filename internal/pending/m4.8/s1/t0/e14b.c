#include "pre3.h"
struct box { plain_fn **pp; };
typedef void filler_fn(struct box *b)
    CERASTES_REQUIRES(cerastes_owns(*b) && b->pp != NULL && cerastes_owns(*b->pp))
    CERASTES_ENSURES(cerastes_owns(*b) && b->pp != NULL && cerastes_owns(*b->pp));
first_fn **where(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r)) { static first_fn *s; return &s; }
int use(filler_fn *f) CERASTES_REQUIRES(f != NULL)
{
  first_fn **c = where();
  plain_fn *mine = NULL;
  struct box b = { &mine };
  f(&b);
  *b.pp = neg;
  if (*c == NULL) return 0;
  int r = (*c)(1);
  CERASTES_CHECK(r >= 0);
  return r;
}
