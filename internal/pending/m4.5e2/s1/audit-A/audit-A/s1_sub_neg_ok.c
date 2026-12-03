#include <cerastes.h>
int f(void)
    CERASTES_ENSURES(r, r == 40)
{
  int a[5] = {10, 20, 30, 40, 50};
  int *p = a + 2;
  int n = -1;
  return *(p - n);
}
