#include <cerastes.h>
#include <stdlib.h>
struct P { int x; int y; };
struct P ga[2];
CERASTES_PURE bool x_zero(int k, const struct P *p, int m)
{
  return !(0 <= k && k < m) || p[k].x == 0;
}
int main(void)
{
  CERASTES_CHECK(ga[0].x == 0 && ga[1].x == 0);
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && cerastes_forall(x_zero, ga, 2))
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    ga[i].y = 7;
    i = i + 1;
  }
  return 0;
}
