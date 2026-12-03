#include <cerastes.h>
struct Q { int a[2]; int k; };
int g(struct Q *q)
    CERASTES_REQUIRES(cerastes_owns(*q))
    CERASTES_ENSURES(r, cerastes_owns(*q) && r == q->k)
{
  return q->k;
}
int f(struct Q *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 3))
    CERASTES_ENSURES(r, cerastes_owns_range(p, 3))
{
  return g(p + 1);
}
