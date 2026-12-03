#include <cerastes.h>
int f(int m[][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(m, n) && n >= 2)
    CERASTES_ENSURES(r, cerastes_owns_range(m, n))
{
  m += 1;
  return m[0][0];
}
