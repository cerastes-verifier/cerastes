#include <cerastes.h>
void f(int *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 2))
    CERASTES_ENSURES(cerastes_owns_range(p, 2) && p[0] == cerastes_old(*(p + 1)))
{
  p[0] = p[1];
}
