#include <cerastes.h>
int ga[4];
int *gp = ga;
int *gq = gp + 1;
int f()
    CERASTES_REQUIRES(cerastes_reads(gq))
    CERASTES_ENSURES(r, cerastes_reads(gq))
{
  return gq != nullptr;
}
