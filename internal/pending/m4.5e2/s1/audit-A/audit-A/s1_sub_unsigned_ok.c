#include <cerastes.h>
int f(void)
    CERASTES_ENSURES(r, r == 20)
{
  int a[5] = {10, 20, 30, 40, 50};
  int *p = a + 2;
  unsigned u = 1u;
  return *(p - u);
}
