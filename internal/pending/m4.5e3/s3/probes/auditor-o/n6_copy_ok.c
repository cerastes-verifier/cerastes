#include "common.h"
CERASTES_PURE bool copied(int k, const struct P *p, const struct P *q, int i)
{
  return !(0 <= k && k < i) || p[k].y == cerastes_old(q[k].y);
}
CERASTES_PURE bool kept_q(int k, const struct P *q, int m)
{
  return !(0 <= k && k < m) || q[k].y == cerastes_old(q[k].y);
}
// a right program: p gets q's entry values
void f(struct P *p, struct P *q, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && cerastes_owns_range(q, n) && 1 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p, n) && cerastes_owns_range(q, n) && cerastes_forall(copied, p, q, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(kept_q, q, n) && cerastes_forall(copied, p, q, i))
  CERASTES_DECREASES(n - i)
  while (i < n) { p[i].y = q[i].y; i = i + 1; }
}
