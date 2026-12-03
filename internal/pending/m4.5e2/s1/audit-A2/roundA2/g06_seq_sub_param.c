#include <cerastes.h>
int f(int *a)
    CERASTES_REQUIRES(cerastes_owns_range(a, 2))
    CERASTES_ENSURES(r, cerastes_owns_range(a, 2))
{
  int *q = a + 1;
  return *(q - 1) + (a[0] = 5);
}
