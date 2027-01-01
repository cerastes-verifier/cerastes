#include <cerastes.h>
#include <stdlib.h>
CERASTES_PREDICATE bool cell(int *p)
{
  return cerastes_owns_block(p);
}
int kill(int *p)
    CERASTES_REQUIRES(cell(p))
    CERASTES_ENSURES(r, r == 7)
{
  CERASTES_UNFOLD(cell(p));
  free(p);
  return 7;
}
struct W { int *p; int *e; };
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
  *p = 1;
  CERASTES_FOLD(cell(p));
  struct W h = {p, p};
  a[ordered(&h)] = kill(p);
  return a[0] + a[1] - 7;
}
