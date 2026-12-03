#include <cerastes.h>
int ga[4];
int *gp = ga + 2;
int f(void)
    CERASTES_REQUIRES(cerastes_reads(gp))
    CERASTES_ENSURES(r, cerastes_reads(gp))
{
  return gp != 0;
}
