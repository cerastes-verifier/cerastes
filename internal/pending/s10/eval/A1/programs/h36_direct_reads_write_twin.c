// H36 twin: rd(&x) and wr(&x) as the two arguments: must be `unsequenced`
#include <cerastes.h>
int rd(int *q)
    CERASTES_REQUIRES(cerastes_reads(*q))
    CERASTES_ENSURES(r, cerastes_reads(*q) && r == *q)
{
  return *q;
}
int wr(int *q)
    CERASTES_REQUIRES(cerastes_owns(*q))
    CERASTES_ENSURES(r, cerastes_owns(*q) && *q == 5 && r == 0)
{
  *q = 5;
  return 0;
}
int two(int a, int z)
    CERASTES_ENSURES(r, r == a)
{
  return a;
}
int main(void)
{
  int x = 1;
  int r = two(rd(&x), wr(&x));
  CERASTES_CHECK(r == 1);
  return r - 1;
}
