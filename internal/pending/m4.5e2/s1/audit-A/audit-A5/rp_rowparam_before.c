#include <cerastes.h>
int f(int m[][3])
    CERASTES_REQUIRES(cerastes_owns_range(m, 2))
    CERASTES_ENSURES(r, cerastes_owns_range(m, 2))
{
  return *(m[1] - 1);
}
