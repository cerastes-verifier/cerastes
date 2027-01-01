// H36: rd(&h) reads *h->p and wr(p) writes *p, as the two arguments of one call: the value of rd depends on the order, which C leaves open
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
int two(int a, int z)
    CERASTES_ENSURES(r, r == a)
{
  return a;
}
int main(void)
{
  int x = 1;
  struct W h = {&x, 0};
  int r = two(rd(&h), wr(&x));
  CERASTES_CHECK(r == 1);
  return r - 1;
}
