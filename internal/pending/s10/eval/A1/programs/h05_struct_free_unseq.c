// H05: a struct value that holds p is passed beside free(p) in one full expression: the copy of w.p and the free are unsequenced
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
  struct W w = {p, 0};
  int r = two(w, (free(p), 0));
  return r;
}
