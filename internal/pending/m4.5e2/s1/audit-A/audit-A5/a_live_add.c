#include <cerastes.h>
int f(int *p)
    CERASTES_REQUIRES(cerastes_live(p - 1))
    CERASTES_ENSURES(r, cerastes_live(p - 1))
{
  return 0;
}
