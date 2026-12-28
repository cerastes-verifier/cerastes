#include "h.h"
void keep(struct P *q)
    CERASTES_REQUIRES(cerastes_owns(*q))
    CERASTES_ENSURES(true);
int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  struct P v[3] = {{0, 0}, {0, 0}, {0, 0}};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && cerastes_forall(x_zero, v, 3))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (i == 1) {
      keep(&v[1]);
    }
    i = i + 1;
  }
  return v[1].x;
}
