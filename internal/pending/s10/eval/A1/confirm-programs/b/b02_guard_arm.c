#include <cerastes.h>
#include <stdlib.h>
struct W { int *p; int *e; int k; };
int ordered(struct W *h)
    CERASTES_REQUIRES(cerastes_reads(*h) && (h->k == 0 ? true : cerastes_live(h->p) && cerastes_live(h->e) && h->p <= h->e))
    CERASTES_ENSURES(r, cerastes_reads(*h) && (h->k == 0 ? true : cerastes_live(h->p) && cerastes_live(h->e)) && 0 <= r && r <= 1)
{
  if (h->k == 0) {
    return 0;
  }
  return h->p < h->e;
}
int main(void)
{
  int a[2] = {0, 0};
  int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return 0;
  }
  struct W h = {p, p + 1, 1};
  a[ordered(&h)] = (free(p), 7);
  return a[0] + a[1] - 7;
}
