#include "h.h"
int g(void) CERASTES_ENSURES(r, r == 0)
{ struct P v[2] = {{0, 0}, {0, 0}};
  struct P w[2];
  w[0].x = 0;
  CERASTES_CHECK(cerastes_forall(x_small, v, 2) && cerastes_forall(x_small, w, 2));
  return 0; }
