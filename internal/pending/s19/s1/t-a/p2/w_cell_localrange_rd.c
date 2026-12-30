#include <cerastes.h>
void g(int *p, int *a, int n)
    CERASTES_REQUIRES(cerastes_reads(*p) && n >= 0 && cerastes_owns_range(a, n))
    CERASTES_ENSURES(cerastes_reads(*p) && n >= 0 && cerastes_owns_range(a, n));
void f(int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(cerastes_reads(*p))
{
  int a[2] = {0, 0};
  g(p, a, 2);
  a[0] = 1;
}
