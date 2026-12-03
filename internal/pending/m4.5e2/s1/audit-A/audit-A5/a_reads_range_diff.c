#include <cerastes.h>
int f(int *p, int *e)
    CERASTES_REQUIRES(cerastes_reads_range(p, e - p))
    CERASTES_ENSURES(r, cerastes_reads_range(p, e - p))
{
  return 0;
}
