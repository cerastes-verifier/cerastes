#include <cerastes.h>
struct P { int x; int y; };
CERASTES_PURE bool two(int k, const struct P *p, int m)
{
  return !(0 <= k && k < m) || (k == 0 ? p[k].x == 0 : p[k].x * 0 == 0);
}
void f(struct P *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 2) && p[0].x == 0)
    CERASTES_ENSURES(cerastes_owns_range(p, 2))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && cerastes_forall(two, p, 3))
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    i = i + 1;
  }
}
void g(void)
{
  struct P a[3];
  a[0].x = 0;
  CERASTES_CHECK(cerastes_forall(two, a, 3));
}
