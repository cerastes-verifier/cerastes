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
struct W { int *p; };
int get(struct W *h)
    CERASTES_REQUIRES(cerastes_reads(*h) && cell(h->p))
    CERASTES_ENSURES(r, cerastes_reads(*h) && cell(h->p) && 0 <= r && r <= 1)
{
  CERASTES_UNFOLD(cell(h->p));
  int r = *h->p != 0;
  CERASTES_FOLD(cell(h->p));
  return r;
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
  struct W h = {p};
  a[get(&h)] = kill(p);
  return a[0] + a[1] - 7;
}
