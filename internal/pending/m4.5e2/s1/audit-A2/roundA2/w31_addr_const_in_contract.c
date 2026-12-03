#include <cerastes.h>
int ga[4];
int f(void)
    CERASTES_REQUIRES(cerastes_owns(ga) && *(ga + 2) == 3)
    CERASTES_ENSURES(r, cerastes_owns(ga))
{
  return 0;
}
