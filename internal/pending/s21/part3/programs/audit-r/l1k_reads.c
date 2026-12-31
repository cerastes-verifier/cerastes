#include <cerastes.h>
#include <stdlib.h>
void f(int k)
    CERASTES_REQUIRES(k == 0)
{
  int *q;
  {
    int y = 0;
    q = &y;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(k == 0 || cerastes_reads(*q))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (i == 1) {
      k = 1;
    }
    i = i + 1;
  }
}
