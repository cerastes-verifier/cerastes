// H35 twin: the leaf itself as the argument: must be `unsequenced`
#include <cerastes.h>
#include <stdlib.h>
struct W { int *p; int k; };
int two(int *q, int z)
    CERASTES_REQUIRES(z == 0)
    CERASTES_ENSURES(r, r == 0)
{
  return z;
}
int main(void)
{
  int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return 0;
  }
  struct W h = {p, 0};
  struct W *hp = &h;
  int r = two(hp->p, (free(p), 0));
  return r;
}
