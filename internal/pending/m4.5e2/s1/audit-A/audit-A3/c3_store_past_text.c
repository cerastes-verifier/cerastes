#include <cerastes.h>
struct P { int x; int y; };
void f(struct P *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 3))
    CERASTES_ENSURES(cerastes_owns_range(p, 3))
{
  struct P t = {1, 2};
  *(p + 3) = t;
}
