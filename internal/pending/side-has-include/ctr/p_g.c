#include <cerastes.h>
#define PROGHDR "p_g.c") || (0
#include <cerastes_probe_g.h>
int f(void)
    CERASTES_ENSURES(r, r == PROBE_G)
{
  return PROBE_G;
}
