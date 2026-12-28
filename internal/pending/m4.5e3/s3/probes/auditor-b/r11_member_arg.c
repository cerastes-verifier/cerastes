#include "h.h"
struct W { struct P v[2]; int z; };
void g(struct W *w) CERASTES_REQUIRES(cerastes_owns(*w)) CERASTES_ENSURES(cerastes_owns(*w))
{ w->v[0].x = 0; w->v[1].x = 0;
  CERASTES_CHECK(cerastes_forall(x_nonneg, w->v, 2)); }
