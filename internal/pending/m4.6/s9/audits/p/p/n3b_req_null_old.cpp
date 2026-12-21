#include <cerastes.h>

int never(char *p, int i)
    CERASTES_REQUIRES(i == 0 && !(p <= p + i))
    CERASTES_ENSURES(r, r == 0);

int f()
    CERASTES_ENSURES(r, r == 0)
{
  return never(nullptr, 0);
}
