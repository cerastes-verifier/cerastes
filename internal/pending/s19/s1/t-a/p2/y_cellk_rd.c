#include <cerastes.h>
void g(int *p, int *r)
    CERASTES_REQUIRES(cerastes_reads(*p) && cerastes_owns(*r))
    CERASTES_ENSURES(cerastes_reads(*p) && cerastes_owns(*r));
void f(int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(cerastes_reads(*p))
{
  int k = 0;
  g(p, &k);
  k = 1;
}
