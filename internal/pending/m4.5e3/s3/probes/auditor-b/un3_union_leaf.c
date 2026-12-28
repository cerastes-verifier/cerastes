#include "h.h"
union U { int a; int b; };
struct HU { union U u; int y; };
CERASTES_PURE bool f1(int k, const struct HU *p, int m) { return !(0 <= k && k < m) || p[k].u.a >= 0; }
void g(struct HU *p) CERASTES_REQUIRES(cerastes_owns_range(p, 2) && cerastes_forall(f1, p, 2)) CERASTES_ENSURES(cerastes_owns_range(p, 2))
{ int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && cerastes_forall(f1, p, 2))
  CERASTES_DECREASES(2 - i)
  while (i < 2) { p[i].u.b = -1; i = i + 1; } }
