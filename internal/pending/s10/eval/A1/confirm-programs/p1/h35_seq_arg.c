#include <cerastes.h>
#include <stdlib.h>
struct W { int *p; int k; };
int two(struct W w)
    CERASTES_REQUIRES(w.k == 0)
    CERASTES_ENSURES(r, r == 0)
{
  return w.k;
}
int main(void)
{
  int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return 0;
  }
  struct W h = {p, 0};
  free(p);
  return two(h);
}
