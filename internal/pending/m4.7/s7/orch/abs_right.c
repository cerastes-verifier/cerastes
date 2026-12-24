#include <cerastes.h>
int abs(int x)
    CERASTES_REQUIRES(x > -2147483647)
    CERASTES_ENSURES(r, r >= 0)
{
  return x < 0 ? -x : x;
}
