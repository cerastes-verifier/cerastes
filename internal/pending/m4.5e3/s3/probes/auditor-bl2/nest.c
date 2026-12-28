#include <cerastes.h>
struct P { int x; int y; };
CERASTES_PURE bool any_x(int k, const struct P *p, int m)
{
  return !(0 <= k && k < m) || p[k].x > 0 || p[k].x <= 0;
}
int f(void)
{
  struct P a[3];
  a[0].x = 1;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2)
  CERASTES_INVARIANT(cerastes_forall(any_x, a, 1))
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    int j = 0;
    CERASTES_INVARIANT(0 <= j && j <= 2)
    CERASTES_INVARIANT(cerastes_forall(any_x, a, 3))
    CERASTES_DECREASES(2 - j)
    while (j < 2) {
      j = j + 1;
    }
    i = i + 1;
  }
  return 0;
}
