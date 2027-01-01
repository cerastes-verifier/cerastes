#include <cerastes.h>
#include <stdlib.h>
struct W { int *p; int k; };
int kill(int *p)
    CERASTES_REQUIRES(cerastes_owns_block(p))
    CERASTES_ENSURES(r, r == 0)
{
  free(p);
  return 0;
}
int use(struct W w)
    CERASTES_ENSURES(r, r == w.k)
{
  return w.k;
}
int two(int *w, int k)
    CERASTES_ENSURES(r, r == k)
{
  return k;
}
int main(void)
{
  int x = 0;
  int *q = &x;
  int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return 0;
  }
  int *o = (int *)malloc(sizeof(int));
  if (o == NULL) {
    free(p);
    return 0;
  }
  struct W w = {NULL, 0};
  w = (struct W){p, (free(o), 0)};
  x = w.k;
  free(p);
  return 0;
}
