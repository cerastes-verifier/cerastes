#include <cerastes.h>
void init(int *k)
    CERASTES_REQUIRES(cerastes_owns(*k))
    CERASTES_ENSURES(cerastes_owns(*k));
void g1(int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(cerastes_reads(*p));
void f(int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(cerastes_reads(*p))
{
  int k = 0;
  init(&k);
  g1(p);
  k = 1;
}
