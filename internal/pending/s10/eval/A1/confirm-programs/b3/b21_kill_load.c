#include <cerastes.h>
#include <stdlib.h>
struct W { int *p; };
int kill_m(struct W *h)
    CERASTES_REQUIRES(cerastes_owns(*h) && h->p != NULL && cerastes_owns_block(h->p))
    CERASTES_ENSURES(r, cerastes_owns(*h) && h->p == NULL && r == 7)
{
  free(h->p);
  h->p = NULL;
  return 7;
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
  a[p != NULL ? 1 : 0] = kill_m(&h);
  return a[0] + a[1] - 7;
}
