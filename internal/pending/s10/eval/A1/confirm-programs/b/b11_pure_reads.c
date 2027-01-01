#include <cerastes.h>
#include <stdlib.h>
struct W { int *p; };
CERASTES_PURE int get(const struct W *h)
    CERASTES_REQUIRES(cerastes_reads(*h) && cerastes_reads(*h->p))
    CERASTES_ENSURES(r, 0 <= r && r <= 1)
{
  return *h->p != 0;
}
int main(void)
{
  int a[2] = {0, 0};
  int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return 0;
  }
  *p = 1;
  struct W h = {p};
  a[get(&h)] = (free(p), 7);
  return a[0] + a[1] - 7;
}
