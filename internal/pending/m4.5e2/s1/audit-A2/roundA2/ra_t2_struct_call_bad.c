#include <cerastes.h>
struct P { int x; int y; };
int g(struct P *q)
    CERASTES_REQUIRES(cerastes_owns(*q))
    CERASTES_ENSURES(r, cerastes_owns(*q) && r == q->x)
{
  return q->x;
}
int f(struct P *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 3))
    CERASTES_ENSURES(r, cerastes_owns_range(p, 3))
{
  return g(p + 3);
}
