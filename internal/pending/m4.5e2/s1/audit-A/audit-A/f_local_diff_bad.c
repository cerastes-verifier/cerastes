#include <cerastes.h>
long f(void)
    CERASTES_ENSURES(r, r == 3)
{
  int a[4] = {0, 0, 0, 0};
  return &a[3] - &a[1];
}
