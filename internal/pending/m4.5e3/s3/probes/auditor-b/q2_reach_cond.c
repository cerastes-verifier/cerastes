#include "h.h"
CERASTES_PURE bool f1(int k, const struct I *p, int m) { return (0 <= k && k < m) ? (p[k].used ? p[k].v <= 2147483647 : true) : true; }
int g(void) CERASTES_ENSURES(r, r == 0)
{ struct I v[2];
  v[0].used = false; v[1].used = true;
  CERASTES_CHECK(cerastes_forall(f1, v, 2));
  return 0; }
