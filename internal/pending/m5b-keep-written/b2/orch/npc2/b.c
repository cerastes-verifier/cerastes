#include <cerastes.h>
int *f(int *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 2))
    CERASTES_ENSURES(r, cerastes_owns_range(p, 2) && r == p + 1)
{
  return (int *)((0 ? (void *)(int)(float)0 : p) + 1);
}
