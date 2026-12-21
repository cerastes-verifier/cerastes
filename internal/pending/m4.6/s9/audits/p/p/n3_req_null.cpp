#include <cerastes.h>

int never(char *p)
    CERASTES_REQUIRES(!(p <= p))
    CERASTES_ENSURES(r, r == 0);

int f()
    CERASTES_ENSURES(r, r == 0)
{
  return never(nullptr);
}
