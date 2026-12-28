#include "h.h"
struct H { struct P *h; int z; };
void g(struct H *s) CERASTES_REQUIRES(cerastes_owns(*s) && cerastes_owns_range(s->h, 2)) CERASTES_ENSURES(cerastes_owns(*s) && cerastes_owns_range(s->h, 2))
{ int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && cerastes_forall(x_small, s->h, 2))
  CERASTES_DECREASES(2 - i)
  while (i < 2) { i = i + 1; }
  CERASTES_CHECK(cerastes_forall(x_small, s->h, 3)); }
