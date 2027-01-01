// H36: live(h->p) beside a call that takes the whole block (owns_block) and frees it
#include <cerastes.h>
#include <stdlib.h>
struct W { int *p; int k; };
int use_h(struct W *h)
    CERASTES_REQUIRES(cerastes_reads(*h) && cerastes_live(h->p))
    CERASTES_ENSURES(r, cerastes_reads(*h) && cerastes_live(h->p) && r == 1)
{
  return h->p != NULL;
}
int kill(int *q)
    CERASTES_REQUIRES(q != NULL && cerastes_owns_block(q))
    CERASTES_ENSURES(r, r == 0)
{
  free(q);
  return 0;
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
  *p = 0;
  struct W h = {p, 0};
  int r = two(use_h(&h), kill(p));
  return r - 1;
}
