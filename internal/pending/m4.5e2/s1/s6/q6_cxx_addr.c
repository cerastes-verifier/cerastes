#include <cerastes.h>

int *addr_of_deref(int *p, int n, int i)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= i && i < n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n))
{
  (void)n;
  return &*(p + i);
}
