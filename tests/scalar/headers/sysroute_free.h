// A header with no construct that the front end relaxes in a system file (question 628's routes).
#include <cerastes.h>

static inline int sysroute_inc(int x)
    CERASTES_REQUIRES(x >= 0 && x < 1000)
    CERASTES_ENSURES(r, r == x + 1)
{
  return x + 1;
}
