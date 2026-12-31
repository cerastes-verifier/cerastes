#include <cerastes.h>
#include <stddef.h>
int g;
void f(int *p, int *q)
    CERASTES_REQUIRES(cerastes_reads(g) && cerastes_reads(*p) && cerastes_owns(*q) && g == 5)
    CERASTES_ENSURES(cerastes_reads(g) && cerastes_reads(*p) && cerastes_owns(*q) && g == 5)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    *q = i;
    i = i + 1;
  }
}
