#include <cerastes.h>
int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  int a[2] = {1, 2};
  int *p = a + 1;
  int *q = &a[1];
  return p == q;
}
