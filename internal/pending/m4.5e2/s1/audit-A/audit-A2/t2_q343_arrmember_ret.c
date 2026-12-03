#include <cerastes.h>
struct Q { int a[2]; int k; };
struct Q *f(struct Q *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 3))
    CERASTES_ENSURES(r, cerastes_owns_range(p, 3))
{
  return p + 3;
}
