#include <cerastes.h>
int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  int a[4] = {0, 0, 0, 0};
  return &a[1] < &a[2];
}
