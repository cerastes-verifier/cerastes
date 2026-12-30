#include <cerastes.h>
int ga[3];
void f(int *q)
    CERASTES_REQUIRES(cerastes_owns(*q))
    CERASTES_ENSURES(cerastes_owns(*q))
{
  if (q == &ga[2]) {
    int i = 0;
    CERASTES_INVARIANT(0 <= i && i <= 3)
    CERASTES_DECREASES(3 - i)
    while (i < 3) {
      ga[2] = i;
      i = i + 1;
    }
  }
}
