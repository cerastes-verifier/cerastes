#include <cerastes.h>
int g[3] = {1, 2, 3};
int f(int i)
    CERASTES_REQUIRES(0 <= i && i < 3 && cerastes_reads(g))
    CERASTES_ENSURES(r, cerastes_reads(g) && r == g[i])
{
  return *(g + i);
}
