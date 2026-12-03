#include <cerastes.h>
int f(int *p)
    CERASTES_REQUIRES(cerastes_owns(*(p + 1)))
    CERASTES_ENSURES(r, cerastes_owns(*(p + 1)))
{
  return p[1];
}
