#include <cerastes.h>
struct P { int x; int y; };
long f(struct P *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 3))
    CERASTES_ENSURES(r, cerastes_owns_range(p, 3) && r == 2)
{
  struct P *q = p + 2;
  if (p < q) {
    return q - p;
  }
  return 0;
}
