#include <cerastes.h>
struct P { int x; int y; };
struct P ga[4];
CERASTES_PURE bool same(int k, const struct P *p, const struct P *q, int m)
{
  return !(0 <= k && k < m) || p[k].x == q[k].x;
}
CERASTES_PURE bool le(int k, const struct P *p, int m)
{
  return !(0 <= k && k < m) || p[k].x <= p[k + 1].x;
}
void f(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, 2) && n == 0)
    CERASTES_ENSURES(cerastes_owns_range(p, 2))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && cerastes_forall(same, p, ga, n))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i = i + 1;
  }
}
void g(struct P *q, int n)
    CERASTES_REQUIRES(cerastes_owns(q->x) && n == 0)
    CERASTES_ENSURES(cerastes_owns(q->x))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && cerastes_forall(le, ga, n))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i = i + 1;
  }
}
