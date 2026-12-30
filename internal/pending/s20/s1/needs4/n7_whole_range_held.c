#include <cerastes.h>
int ga[3];
void f(int *q)
    CERASTES_REQUIRES(cerastes_owns(ga) && cerastes_owns(*q) && *q == 7)
    CERASTES_ENSURES(cerastes_owns(ga) && cerastes_owns(*q))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    ga[i] = i;
    i = i + 1;
  }
  CERASTES_CHECK(*q == 7);
}
