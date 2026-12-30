// CH2O, p.28 (2.5.4): defined: with p == q, f returns the value before the store
#include <cerastes.h>
#include <stdlib.h>

int f(int *p, int *q)
    CERASTES_REQUIRES(cerastes_owns(*p) && cerastes_reads(*q))
    CERASTES_ENSURES(cerastes_owns(*p) && cerastes_reads(*q))
{
  int z = *q;
  *p = 10;
  return z;
}

int main(void)
{
  int x = 1;
  int r = f(&x, &x);
  CERASTES_CHECK(r == 1);
  return 0;
}
