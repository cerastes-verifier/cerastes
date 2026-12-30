#include <cerastes.h>
void g(int *rp, int *ap, int *r)
    CERASTES_REQUIRES(cerastes_owns(*rp) && cerastes_reads(*ap) && cerastes_owns(*r))
    CERASTES_ENSURES(cerastes_owns(*rp) && cerastes_reads(*ap) && cerastes_owns(*r));
void f(int *rp, int *ap)
    CERASTES_REQUIRES(cerastes_owns(*rp) && cerastes_reads(*ap))
    CERASTES_ENSURES(cerastes_owns(*rp) && cerastes_reads(*ap))
{
  int r = 0;
  g(rp, ap, &r);
}
