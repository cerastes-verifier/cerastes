#include <cerastes.h>
#define PROGHDR "p_h.c"
#include <cerastes_probe_h.h>
int f(void)
    CERASTES_ENSURES(r, r == PROBE_H)
{
  return PROBE_H;
}
