// H36: live(h->p), a liveness share of a LOADED pointer, beside free(p) in the other argument: the two calls are not ordered by C
// (C23 6.5.2.2p10); where free(p) runs first, use_h is called against its `requires` and compares a pointer whose object has ended (C23 6.2.4p2)
#include <cerastes.h>
#include <stdlib.h>
struct W { int *p; int k; };
int use_h(struct W *h)
    CERASTES_REQUIRES(cerastes_reads(*h) && cerastes_live(h->p))
    CERASTES_ENSURES(r, cerastes_reads(*h) && cerastes_live(h->p) && r == 1)
{
  return h->p != NULL;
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
  struct W h = {p, 0};
  int r = two(use_h(&h), (free(p), 0));
  return r - 1;
}
