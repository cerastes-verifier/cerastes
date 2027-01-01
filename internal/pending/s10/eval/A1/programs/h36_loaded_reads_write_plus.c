// H36: the same two calls as the operands of `+`
#include <cerastes.h>
struct W { int *p; int k; };
int rd(struct W *h)
    CERASTES_REQUIRES(cerastes_reads(*h) && cerastes_reads(*h->p))
    CERASTES_ENSURES(r, cerastes_reads(*h) && cerastes_reads(*h->p) && r == *h->p)
{
  return *h->p;
}
int wr(int *q)
    CERASTES_REQUIRES(cerastes_owns(*q))
    CERASTES_ENSURES(r, cerastes_owns(*q) && *q == 5 && r == 0)
{
  *q = 5;
  return 0;
}
int main(void)
{
  int x = 1;
  struct W h = {&x, 0};
  int r = wr(&x) + rd(&h);
  CERASTES_CHECK(r == 5);
  return r - 5;
}
