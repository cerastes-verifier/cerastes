#include <cerastes.h>
#include <stdlib.h>
void f(int *a)
    CERASTES_REQUIRES(cerastes_owns_range(a, 2) && a[0] == 0)
    CERASTES_ENSURES(cerastes_owns_range(a, 2))
{
  int *q;
  {
    int y = 0;
    q = &y;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(a[0] == 0 || cerastes_reads(*q))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (i == 1) {
      a[0] = 1;
    }
    i = i + 1;
  }
}
