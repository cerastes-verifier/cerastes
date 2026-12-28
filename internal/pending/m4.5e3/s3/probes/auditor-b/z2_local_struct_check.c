#include "h.h"
int g(void) CERASTES_ENSURES(r, r == -1)
{ struct P s;
  s.y = 0;
  CERASTES_CHECK(cerastes_forall(x_small, &s, 1));
  return -1; }
