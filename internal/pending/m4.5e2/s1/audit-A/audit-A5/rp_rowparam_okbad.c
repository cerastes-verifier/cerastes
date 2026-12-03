#include <cerastes.h>
int f(int m[][3])
    CERASTES_REQUIRES(cerastes_owns_range(m, 2))
    CERASTES_ENSURES(r, cerastes_owns_range(m, 2) && r == m[1][1])
{
  int *e = m[1] + 3;
  return *(e - 1);
}
