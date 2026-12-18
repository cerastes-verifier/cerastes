#include <cerastes.h>
#define PROGHDR "p_f.c"
#include <cerastes_probe_f.h>
int f(void)
    CERASTES_ENSURES(r, r == PROBE_F)
{
  return PROBE_F;
}
