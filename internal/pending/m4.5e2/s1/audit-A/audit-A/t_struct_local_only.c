#include <cerastes.h>
struct P { int x; int y; };
int f(struct P *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 3))
    CERASTES_ENSURES(r, cerastes_owns_range(p, 3) && r == p[1].x + p[0].y)
{
  struct P *q = p + 1;
  struct P *s = q - 1;
  return q->x + s->y;
}
