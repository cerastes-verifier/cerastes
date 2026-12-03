#include <cerastes.h>
struct P { int x; int y; };
int f(struct P *a)
    CERASTES_REQUIRES(cerastes_owns_range(a, 3))
    CERASTES_ENSURES(r, cerastes_owns_range(a, 3) && r == a[0].y)
{
  struct P *p = a + 2;
  struct P t = *(p - 2);
  return t.y;
}
