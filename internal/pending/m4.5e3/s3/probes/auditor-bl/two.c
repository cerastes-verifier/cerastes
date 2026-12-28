#include <cerastes.h>
struct P { int x; int y; };
CERASTES_PURE bool any_x(int k, const struct P *p, int m)
{
  return !(0 <= k && k < m) || p[k].x > 0 || p[k].x <= 0;
}
void f(void)
{
  struct P a[3];
  a[0].x = 1;
  CERASTES_CHECK(cerastes_forall(any_x, a, 1));
  CERASTES_CHECK(cerastes_forall(any_x, a, 3));
}
