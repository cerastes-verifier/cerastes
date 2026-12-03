#include <cerastes.h>
struct P { int x; int y; };
int f(struct P *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 3))
    CERASTES_ENSURES(r, cerastes_owns_range(p, 3))
{
  struct P t = *(3 + p);
  return t.x;
}
