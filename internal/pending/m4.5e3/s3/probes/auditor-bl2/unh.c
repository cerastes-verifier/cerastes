#include <cerastes.h>
struct P { int x; int y; };
struct P ga[2];
CERASTES_PURE bool any_x(int k, const struct P *p, int m)
{
  return !(0 <= k && k < m) || p[k].x > 0 || p[k].x <= 0;
}
int f(int n)
    CERASTES_REQUIRES(n == 0)
    CERASTES_ENSURES(r, r == 0)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2)
  CERASTES_INVARIANT(cerastes_forall(any_x, ga, n))
  CERASTES_INVARIANT(cerastes_forall(any_x, ga, 2))
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    i = i + 1;
  }
  return 0;
}
