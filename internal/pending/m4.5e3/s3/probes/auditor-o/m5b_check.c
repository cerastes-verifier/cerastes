#include "common.h"
void f(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  CERASTES_CHECK(cerastes_forall(kept_y, p, n));
}
