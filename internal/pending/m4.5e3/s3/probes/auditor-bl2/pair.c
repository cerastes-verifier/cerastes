#include <cerastes.h>
struct P { int x; int y; };
struct P ga[2];
CERASTES_PURE bool g(int k, int j, const struct P *p, int m, int c)
{
  return !(0 <= k && k < m && 0 <= j && j < m) || (p[k].x == 0 && (c == 0 || p[j].y == 0));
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
      q->x = 7;
      i = i + 1;
    }
  }
}
