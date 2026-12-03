#include <cerastes.h>
int f(void)
    CERASTES_ENSURES(r, r == 2)
{
  int a[3] = {1, 2, 3};
  (*(a + 1))++;
  return a[2] - 1;
}
