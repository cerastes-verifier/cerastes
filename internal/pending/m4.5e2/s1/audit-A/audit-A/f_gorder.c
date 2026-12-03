#include <cerastes.h>
int ga[4];
int f(void)
    CERASTES_REQUIRES(cerastes_reads(ga))
    CERASTES_ENSURES(r, cerastes_reads(ga) && r == 1)
{
  return &ga[1] < &ga[2];
}
