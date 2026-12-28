#include "h.h"
struct I gu[2];
CERASTES_PURE bool unused(int k, const struct I *p, int m) { return !(0 <= k && k < m) || !p[k].used; }
int g(int flag) CERASTES_REQUIRES(flag <= 0 || cerastes_owns(gu)) CERASTES_ENSURES(r, (flag <= 0 || cerastes_owns(gu)) && r == 0)
{ int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && cerastes_forall(unused, gu, 2) && cerastes_forall(used_nonneg, gu, 2))
  CERASTES_DECREASES(2 - i)
  while (i < 2) { i = i + 1; }
  return 0; }
