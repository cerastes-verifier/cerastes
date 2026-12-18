#include <cerastes.h>
#define P(x) __has_##x
#define PROBE_CFG P(include)("p_c.c")
#include <cerastes_probe_c.h>
int f(void)
    CERASTES_ENSURES(r, r == PROBE_C)
{
  return PROBE_C;
}
