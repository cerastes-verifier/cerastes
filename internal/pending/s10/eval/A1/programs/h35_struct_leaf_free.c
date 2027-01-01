// H35: a struct result whose pointer leaf is no argument of its call, beside free(p) in the other argument of one call
#include <cerastes.h>
#include <stdlib.h>
struct W { int *p; int k; };
struct W get(struct W *h)
    CERASTES_REQUIRES(cerastes_reads(*h))
    CERASTES_ENSURES(r, cerastes_reads(*h) && r.p == h->p && r.k == h->k)
{
  return *h;
}
int two(struct W w, int z)
    CERASTES_REQUIRES(z == 0 && w.k == 0)
    CERASTES_ENSURES(r, r == 0)
{
  return w.k + z;
}
int main(void)
{
  int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return 0;
  }
  struct W h = {p, 0};
  int r = two(get(&h), (free(p), 0));
  return r;
}
