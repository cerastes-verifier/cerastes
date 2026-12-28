#include "h.h"
struct C { char c; int x; };
CERASTES_PURE bool f1(int k, const struct C *p, int m) { return !(0 <= k && k < m) || p[k].x <= p[k + 1].c || p[k].x > p[k + 1].c; }
CERASTES_PURE bool f2(int k, const struct C *p, int m) { return !(0 <= k && k < m) || (p[k].x <= p[k + 1].c) == (p[k].x <= p[k + 1].c); }
int g(void) CERASTES_ENSURES(r, r == 0)
{ struct C v[2];
  v[0].x = 0; v[1].x = 0; v[0].c = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && cerastes_forall(f2, v, 1))
  CERASTES_DECREASES(2 - i)
  while (i < 2) { i = i + 1; }
  return 0; }
