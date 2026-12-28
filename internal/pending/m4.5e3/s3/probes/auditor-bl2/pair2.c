#include <cerastes.h>
struct P { int x; int y; };
struct P ga[4];
CERASTES_PURE bool le(int k, const struct P *p, int m, int c)
{
  return !(0 <= k && k < m) || c == 0 || ((p[k].x < 5) & (p[k + 1].x < 5));
}
void f(struct P *q, int c)
    CERASTES_REQUIRES(cerastes_owns(q->x) && c == 0)
    CERASTES_ENSURES(cerastes_owns(q->x))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && cerastes_forall(le, ga, 1, c))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i = i + 1;
  }
}
