// H21: the expressions of an initializer list are indeterminately sequenced in C (C23 6.7.10p24): *p may be read after kill(p) freed it
#include <cerastes.h>
#include <stdlib.h>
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
  int a[2] = {*p, kill(p)};
  return a[0] + a[1];
}
