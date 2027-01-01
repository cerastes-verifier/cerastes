#include <cerastes.h>
#include <stdlib.h>
struct W { int *p; int *e; int n; };
int ordered(struct W *h)
    CERASTES_REQUIRES(cerastes_reads(*h) && h->n >= 0 && cerastes_reads_range(h->p, h->n) && cerastes_reads_range(h->e, h->n) && h->p <= h->e)
    CERASTES_ENSURES(r, cerastes_reads(*h) && cerastes_reads_range(h->p, h->n) && cerastes_reads_range(h->e, h->n) && 0 <= r && r <= 1)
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
  struct W h = {p, p + 1, 0};
  a[ordered(&h)] = (free(p), 7);
  return a[0] + a[1] - 7;
}
