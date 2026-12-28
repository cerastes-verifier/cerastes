#include "h.h"
struct W { struct P v[2]; int z; };
void g(struct W *w) CERASTES_REQUIRES(cerastes_owns(*w) && cerastes_forall(x_nonneg, w->v, 2)) CERASTES_ENSURES(cerastes_owns(*w) && cerastes_forall(x_nonneg, w->v, 2))
{ w->v[0].x = -1; }
