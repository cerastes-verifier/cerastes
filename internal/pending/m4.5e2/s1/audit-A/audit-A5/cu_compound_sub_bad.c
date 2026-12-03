#include <cerastes.h>
int f(void)
    CERASTES_ENSURES(r, r == 4)
{
  int a[3] = {1, 2, 3};
  int *e = a + 3;
  *(e - 1) += 2;
  return a[1];
}
