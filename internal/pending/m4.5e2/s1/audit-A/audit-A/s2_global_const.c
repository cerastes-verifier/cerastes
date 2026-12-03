#include <cerastes.h>
int g[3] = {1, 2, 3};
int f(void)
    CERASTES_REQUIRES(cerastes_reads(g))
    CERASTES_ENSURES(r, cerastes_reads(g) && r == 2)
{
  return *(g + 1);
}
