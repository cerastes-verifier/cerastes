#include <cerastes.h>
int g;
void f(int *q)
    CERASTES_REQUIRES(cerastes_owns(*q) && *q == 5)
    CERASTES_ENSURES(cerastes_owns(*q))
{
  if (q == &g) {
    int i = 0;
    CERASTES_INVARIANT(0 <= i && i <= 3)
    CERASTES_DECREASES(3 - i)
    while (i < 3) {
      g = 5;
      i = i + 1;
    }
    CERASTES_CHECK(*q == 5);
  }
}
