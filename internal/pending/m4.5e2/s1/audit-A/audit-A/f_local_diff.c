#include <cerastes.h>
long f(void)
    CERASTES_ENSURES(r, r == 2)
{
  int a[4] = {0, 0, 0, 0};
  return &a[3] - &a[1];
}
