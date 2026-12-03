#include <cerastes.h>
int ga[4];
int f(void)
    CERASTES_REQUIRES(cerastes_owns(ga))
    CERASTES_ENSURES(r, cerastes_owns(ga))
{
  CERASTES_CHECK(*(ga + 2) == ga[2]);
  return 0;
}
