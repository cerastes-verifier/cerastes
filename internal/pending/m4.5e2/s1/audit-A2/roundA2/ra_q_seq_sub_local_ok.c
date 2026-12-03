#include <cerastes.h>
int f(void)
    CERASTES_ENSURES(r, r == 5)
{
  int a[2] = {0, 0};
  int *q = a + 1;
  return *(q - 1) + (a[1] = 5);
}
