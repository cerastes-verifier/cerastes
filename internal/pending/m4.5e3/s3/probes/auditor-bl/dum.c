#include <cerastes.h>
struct P { int x; int y; };
struct P ga[2];
CERASTES_PURE bool g(int k, const struct P *p, int m, int c)
{
  return !(0 <= k && k < m) || (p[k].x == 0 && (c == 0 || p[k].y == 0));
}
void f(int c)
    CERASTES_REQUIRES(cerastes_owns(ga[0].x) && ga[0].x == 0 && c == 0)
    CERASTES_ENSURES(cerastes_owns(ga[0].x))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && cerastes_forall(g, ga, 1, c))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    ga[0].x = 7;
    i = i + 1;
  }
}
