#include <cerastes.h>
#include <cerastes_probe_d.h>
int f(void)
    CERASTES_ENSURES(r, r == PROBE_D)
{
  return PROBE_D;
}
