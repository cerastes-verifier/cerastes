// right
#include <cerastes.h>
struct P { int x; int y; };
struct P ga[40];
CERASTES_PURE bool x_is(int k, const struct P *p, int m) { return !(0 <= k && k < m) || p[k].x == k; }
void fill(void) CERASTES_REQUIRES(cerastes_owns(ga)) CERASTES_ENSURES(cerastes_owns(ga) && cerastes_forall(x_is, ga, 40))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 40 && cerastes_forall(x_is, ga, i))
  CERASTES_DECREASES(40 - i)
  while (i < 40) { ga[i].x = i; ga[i].y = i; i++; }
}
void again(void) CERASTES_REQUIRES(cerastes_owns(ga) && cerastes_forall(x_is, ga, 40)) CERASTES_ENSURES(cerastes_owns(ga) && cerastes_forall(x_is, ga, 40))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 40 && cerastes_forall(x_is, ga, 40))
  CERASTES_DECREASES(40 - i)
  while (i < 40) { ga[i].x = i; ga[i].y = ga[i].x; i++; }
}
