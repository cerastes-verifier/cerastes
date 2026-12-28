#include <cerastes.h>
#include <stddef.h>
int glen;
//W an unheld global scalar in an ensures without a quantifier, declaration only, never called
void u15(const int *a)
    CERASTES_REQUIRES(cerastes_reads_range(a, 4))
    CERASTES_ENSURES(cerastes_reads_range(a, 4) && glen == 4);
//OK
int dummy(void)
{
  return 0;
}
