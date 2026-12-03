#include <cerastes.h>
int ga[4] = {1, 2, 3, 4};
int f(void)
    CERASTES_REQUIRES(cerastes_reads(ga))
    CERASTES_ENSURES(r, cerastes_reads(ga) && r == 3)
{
  return *(ga + 2);
}
