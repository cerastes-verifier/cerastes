// H36: as h36_live_loaded; the callee orders two pointers into the block (h->p < h->e), which ASan's pointer-pair check sees once the block is freed
#include <cerastes.h>
#include <stdlib.h>
struct W { int *p; int *e; };
int ordered(struct W *h)
    CERASTES_REQUIRES(cerastes_reads(*h) && cerastes_live(h->p) && cerastes_live(h->e) && h->p <= h->e)
    CERASTES_ENSURES(r, cerastes_reads(*h) && cerastes_live(h->p) && cerastes_live(h->e) && 0 <= r && r <= 1)
{
  return h->p < h->e;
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
  struct W h = {p, p + 1};
  int r = two(ordered(&h), (free(p), 0));
  return r > 5;
}
