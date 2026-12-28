#include "h.h"
struct P ga[2];
void g(void) CERASTES_REQUIRES(cerastes_owns(ga) && cerastes_forall(x_nonneg, ga, 2)) CERASTES_ENSURES(cerastes_owns(ga) && cerastes_forall(x_nonneg, ga, 2))
{ ga[0].x = -1; }
