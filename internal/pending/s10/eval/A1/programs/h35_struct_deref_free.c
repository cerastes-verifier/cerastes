// H35: a struct read through a pointer (its pointer leaf p is loaded from a cell) as one argument, free(p) in the other
#include <cerastes.h>
#include <stdlib.h>
struct W { int *p; int k; };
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
  struct W *hp = &h;
  int r = two(*hp, (free(p), 0));
  return r;
}
