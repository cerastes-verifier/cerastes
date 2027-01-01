// H30 vacuity probe (gen.py): tt
#include <cerastes.h>
#include <stdlib.h>
int f(const int *p, const int *q)
    CERASTES_REQUIRES(cerastes_reads(*p) && cerastes_reads(*q))
    CERASTES_ENSURES(r, cerastes_reads(*p) && cerastes_reads(*q))
{
  CERASTES_CHECK(1 == 1);
  return (*p > 0) + (*q > 0) + (p == q);
}
int main(void)
{
  int x = 1;
  int y = 2;
  int r = f(&x, &x);
  int r2 = f(&x, &y);
  x = 3;
  r = (r > 0) + (r2 > 0);
  CERASTES_CHECK(1 == 1);
  return r > 100;
}
