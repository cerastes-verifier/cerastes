#include <cerastes.h>
int f(void)
    CERASTES_ENSURES(r, r == 20)
{
  int a[5] = {10, 20, 30, 40, 50};
  int *p = a + 2;
  signed char c = -1;
  return *(p + c);
}
