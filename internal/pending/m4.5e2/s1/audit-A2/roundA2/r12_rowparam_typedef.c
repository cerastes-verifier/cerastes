#include <cerastes.h>
typedef int Row[3];
int f(Row *m, int n)
    CERASTES_REQUIRES(cerastes_owns_range(m, n) && n >= 2)
    CERASTES_ENSURES(r, cerastes_owns_range(m, n))
{
  return (*(m + 1))[0];
}
