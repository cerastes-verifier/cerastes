#include "h.h"
void g(struct P *p, int c) CERASTES_REQUIRES(cerastes_owns_range(p, 1)) CERASTES_ENSURES(cerastes_owns_range(p, 1))
{ struct P *q = p;
  if (c) { q = NULL; }
  CERASTES_CHECK(cerastes_forall(x_small, q, 1)); }
