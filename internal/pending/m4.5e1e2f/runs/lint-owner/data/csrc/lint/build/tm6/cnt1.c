#include <cerastes.h>
struct P { int x; int y; };
struct T { struct P v[2]; int n; };
int f(struct T *p)
    CERASTES_REQUIRES(cerastes_owns(p->n))
    CERASTES_ENSURES(r, cerastes_owns(p->n) && r == p->v[0].x)
{
  return p->v[0].x;
}
