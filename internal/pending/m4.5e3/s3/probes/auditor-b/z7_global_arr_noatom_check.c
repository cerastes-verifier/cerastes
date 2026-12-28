#include "h.h"
struct P ga[2];
int g(void) CERASTES_ENSURES(r, r == 0)
{ CERASTES_CHECK(cerastes_forall(x_small, ga, 2));
  return 0; }
