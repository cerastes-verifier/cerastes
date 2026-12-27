#include "h.h"
struct F { int x; int y; };
static const struct F K = {1, 2};
int f(void)
    CERASTES_ENSURES(r, r == 2)
{
  struct F t = K;
  return t.y;
}
