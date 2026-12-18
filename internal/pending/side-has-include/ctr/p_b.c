#include <cerastes.h>
#define PROGHDR "p_b.c"
#include <cerastes_probe_b.h>
int f(void)
    CERASTES_ENSURES(r, r == PROBE_B)
{
  return PROBE_B;
}
