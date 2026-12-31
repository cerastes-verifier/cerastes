#include <cerastes.h>
#include <stddef.h>
struct P { int x; int y; int z; };
struct Q { int a; int b; int c; };
CERASTES_PURE bool kept_b(int k, const struct Q *q, int m)
{
  return !(0 <= k && k < m) || q[k].b == cerastes_old(q[k].b);
}
void f(struct P *p, struct Q *q, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && n == 3 && cerastes_owns_range(q, 2))
    CERASTES_ENSURES(cerastes_owns_range(p, n) && cerastes_owns_range(q, 2))
{
  int i = 1;
  CERASTES_INVARIANT(1 <= i && i <= 3 && cerastes_forall(kept_b, q, n))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    p[i].z = 0;
    i = i + 1;
  }
}
