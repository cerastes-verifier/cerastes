#define _FORTIFY_SOURCE 0
#define _FORTIFY_SOURCE 2
#include <cerastes.h>

int two(void)
    CERASTES_ENSURES(r, r == 2)
{
  return _FORTIFY_SOURCE;
}
