#include <cerastes.h>
struct P { int x; int y; };
void f(struct P *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 3))
    CERASTES_ENSURES(cerastes_owns_range(p, 3))
{
  (p - 1)->y = 1;
}
