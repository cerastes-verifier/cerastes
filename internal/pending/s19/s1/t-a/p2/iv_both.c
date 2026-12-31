#include <cerastes.h>
void g2(int *p, int *q)
    CERASTES_REQUIRES(cerastes_reads(*p) && cerastes_owns(*q))
    CERASTES_ENSURES(cerastes_reads(*p) && cerastes_owns(*q));
void f(int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(cerastes_reads(*p))
{
  int k = 0;
  g2(p, &k);
  k = 1;
}
