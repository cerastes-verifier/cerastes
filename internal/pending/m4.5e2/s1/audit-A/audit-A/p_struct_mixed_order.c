#include <cerastes.h>
struct S { int x; int y; };
int f(struct S *s)
    CERASTES_REQUIRES(cerastes_owns(*s))
    CERASTES_ENSURES(r, cerastes_owns(*s))
{
  return &s->x < &s->y;
}
