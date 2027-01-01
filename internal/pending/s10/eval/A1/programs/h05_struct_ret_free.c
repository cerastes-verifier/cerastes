// H05: a struct result that holds p beside free(p): mk(p) and free(p) in the two arguments
#include <cerastes.h>
#include <stdlib.h>
struct W { int *p; int k; };
struct W mk(int *p)
    CERASTES_ENSURES(r, r.p == p && r.k == 0)
{
  struct W w = {p, 0};
  return w;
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
  struct W w = mk(p);
  int r = two(w, (free(p), 0));
  return r;
}
