#include <cerastes.h>
void g(int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(cerastes_reads(*p));
void f(int *p, int *q)
    CERASTES_REQUIRES(cerastes_reads(*p) && cerastes_owns(*q))
    CERASTES_ENSURES(cerastes_reads(*p) && cerastes_owns(*q))
{
  g(p);
}
