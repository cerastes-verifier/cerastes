#include <cerastes.h>
int folded(void)
    CERASTES_ENSURES(r, r == 3)
{
  return __builtin_ctz(8u);
}
