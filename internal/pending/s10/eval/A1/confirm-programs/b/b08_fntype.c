#include <cerastes.h>
#include <stdlib.h>
struct W { int *p; int *e; };
typedef int ord_f(struct W *h)
    CERASTES_REQUIRES(cerastes_reads(*h) && cerastes_live(h->p) && cerastes_live(h->e) && h->p <= h->e)
    CERASTES_ENSURES(r, cerastes_reads(*h) && cerastes_live(h->p) && cerastes_live(h->e) && 0 <= r && r <= 1);
int ordered(struct W *h)
    CERASTES_REQUIRES(cerastes_reads(*h) && cerastes_live(h->p) && cerastes_live(h->e) && h->p <= h->e)
    CERASTES_ENSURES(r, cerastes_reads(*h) && cerastes_live(h->p) && cerastes_live(h->e) && 0 <= r && r <= 1)
{
  return h->p < h->e;
}
int main(void)
{
  int a[2] = {0, 0};
  int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return 0;
  }
  struct W h = {p, p + 1};
  ord_f *f = ordered;
  a[f(&h)] = (free(p), 7);
  return a[0] + a[1] - 7;
}
