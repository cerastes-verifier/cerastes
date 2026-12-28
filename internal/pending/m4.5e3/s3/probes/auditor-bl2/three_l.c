#include <cerastes.h>
struct P { bool used; int x; int y; };
struct P ga[2];
CERASTES_PURE bool g(int k, const struct P *p, int m, int c)
{
  return !(0 <= k && k < m) || (c == 0 || (p[k].used && p[k].x == 0 && p[k].y == 0));
}
void f(struct P *q, struct P *r, int c)
    CERASTES_REQUIRES(cerastes_owns(q->x) && cerastes_owns(r->x) && q->x == 0 && c == 0)
    CERASTES_ENSURES(cerastes_owns(q->x) && cerastes_owns(r->x))
{
  if (q == &ga[0]) {
    int i = 0;
    CERASTES_INVARIANT(0 <= i && i <= 3 && cerastes_forall(g, ga, 1, c))
    CERASTES_DECREASES(3 - i)
    while (i < 3) {
      i = i + 1;
    }
  }
}
