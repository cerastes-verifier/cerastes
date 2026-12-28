#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

CERASTES_PURE bool either(int k, const struct P *p, int m)
{
  return !(0 <= k && k < m) || (cerastes_old(p[k].y) == cerastes_old(p[k].y) && p[k].y <= 0);
}

void release(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n));

void given_away(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && n == 1)
{
  release(p, n);
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(either, p, n))  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    i = i + 1;
  }
}
