// H36: rd(&h) reads *h->p (h->p == p); free(p) stands in the other argument of the same call: the two calls are not ordered by C (C23 6.5.2.2p10)
#include <cerastes.h>
#include <stdlib.h>
struct W { int *p; int k; };
int rd(struct W *h)
    CERASTES_REQUIRES(cerastes_reads(*h) && cerastes_reads(*h->p))
    CERASTES_ENSURES(r, cerastes_reads(*h) && cerastes_reads(*h->p) && r == *h->p)
{
  return *h->p;
}
int two(int a, int z)
    CERASTES_ENSURES(r, r == a)
{
  return a;
}
int main(void)
{
  int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return 0;
  }
  *p = 1;
  struct W h = {p, 0};
  int r = two(rd(&h), (free(p), 0));
  return r - 1;
}
