#include <cerastes.h>
#include <stdlib.h>
struct W { int *p; int *e; };
int *get(struct W *h)
    CERASTES_REQUIRES(cerastes_reads(*h) && cerastes_live(h->p))
    CERASTES_ENSURES(r, cerastes_reads(*h) && cerastes_live(h->p) && r == h->p)
{
  return h->p;
}
int main(void)
{
  int a[2] = {0, 0};
  int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return 0;
  }
  struct W h = {p, p + 1};
  a[get(&h) != NULL] = (free(p), 7);
  return a[0] + a[1] - 7;
}
