#include <cerastes.h>
int f(int m[][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(m, n) && n >= 2)
    CERASTES_ENSURES(r, cerastes_owns_range(m, n))
{
  int *q = &(m + 1)[0][1];
  return *q;
}
