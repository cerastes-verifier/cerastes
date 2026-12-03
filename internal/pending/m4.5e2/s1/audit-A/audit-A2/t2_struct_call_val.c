#include <cerastes.h>
struct P { int x; int y; };
void g(struct P *q)
    CERASTES_REQUIRES(cerastes_owns(*q))
    CERASTES_ENSURES(cerastes_owns(*q) && q->x == 9)
{
  q->x = 9;
}
int f(struct P *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 3))
    CERASTES_ENSURES(r, cerastes_owns_range(p, 3) && r == 9)
{
  g(p + 1);
  return p[0].x;
}
