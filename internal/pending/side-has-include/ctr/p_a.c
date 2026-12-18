#include <cerastes.h>
#define PROGHDR "p_a.c"
#include <cerastes_probe_a.h>
int f(void)
    CERASTES_ENSURES(r, r == PROBE_A)
{
  return PROBE_A;
}
