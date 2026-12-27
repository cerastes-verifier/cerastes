#include "h.h"
static const struct B K = {{1, 2, 3, 4}, 5};
int f(void)
    CERASTES_ENSURES(r, r == 4)
{
  struct B t = K;
  return t.a[3];
}
