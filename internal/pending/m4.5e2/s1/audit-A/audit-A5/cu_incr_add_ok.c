#include <cerastes.h>
int f(void)
    CERASTES_ENSURES(r, r == 3)
{
  int a[3] = {1, 2, 3};
  (*(a + 1))++;
  return a[1];
}
