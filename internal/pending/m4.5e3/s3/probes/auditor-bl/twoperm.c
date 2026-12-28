#include <cerastes.h>
struct P { int x; int y; };
CERASTES_PURE bool x_zero(int k, const struct P *p, int m)
{
  return !(0 <= k && k < m) || p[k].x == 0;
}
void f(struct P *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 2) && cerastes_forall(x_zero, p, 2))
    CERASTES_ENSURES(cerastes_owns_range(p, 2))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2)
  CERASTES_INVARIANT(cerastes_forall(x_zero, p, 1))
  CERASTES_INVARIANT(cerastes_forall(x_zero, p, 3))
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    i = i + 1;
  }
}
