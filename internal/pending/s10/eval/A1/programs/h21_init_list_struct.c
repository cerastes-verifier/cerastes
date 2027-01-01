// H21: the same in a struct initializer and in a compound literal
#include <cerastes.h>
#include <stdlib.h>
struct W { int a; int b; };
int kill(int *p)
    CERASTES_REQUIRES(p != NULL && cerastes_owns_block(p))
    CERASTES_ENSURES(r, r == 0)
{
  free(p);
  return 0;
}
int main(void)
{
  int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return 0;
  }
  *p = 0;
  struct W w = {*p, kill(p)};
  return w.a + w.b;
}
