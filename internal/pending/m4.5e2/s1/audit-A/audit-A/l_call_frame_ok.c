#include <cerastes.h>
void set(int *q)
    CERASTES_REQUIRES(cerastes_owns(*q))
    CERASTES_ENSURES(cerastes_owns(*q) && *q == 7)
{
  *q = 7;
}
int f(void)
    CERASTES_ENSURES(r, r == 9)
{
  int a[3] = {1, 2, 3};
  set(a + 2 - 1);
  return a[0] + a[1] + 1;
}
