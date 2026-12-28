#include <cerastes.h>
#include <stddef.h>
struct P { int x; int y; };
struct U { int z; bool used; };
CERASTES_PURE bool zero(int k, const struct P *p, int m)
{
  return !(0 <= k && k < m) || p[k].x == 0;
}
CERASTES_PURE bool on(int k, const struct U *q, int m)
{
  return !(0 <= k && k < m) || q[k].used;
}
CERASTES_PURE bool rel(int k, const struct P *p, const struct U *q, int n, int m)
{
  return !(0 <= k && k < m) || ((!q[k].used || k < n) && (!cerastes_old(q[k].used) || cerastes_old(p[k].x) == 0));
}
void guard_state(struct P *p, struct U *q, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, 1) && cerastes_owns_range(q, 2) && n == 1 && cerastes_forall(zero, p, 1) && cerastes_forall(on, q, 2))
    CERASTES_ENSURES(cerastes_owns_range(p, 1) && cerastes_owns_range(q, 2))
{
  q[1].used = false;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(rel, p, q, 1, 2))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    i = i + 1;
  }
}
