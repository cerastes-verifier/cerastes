#include <cerastes.h>
int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  int a[3] = {1, 2, 3};
  int *e = a + 3;
  return (e - 1)[-2];
}
