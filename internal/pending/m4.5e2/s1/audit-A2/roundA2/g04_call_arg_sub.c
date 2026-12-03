#include <cerastes.h>
void set(int *q)
    CERASTES_REQUIRES(cerastes_owns(*q))
    CERASTES_ENSURES(cerastes_owns(*q) && *q == 5)
{
  *q = 5;
}
int f(void)
    CERASTES_ENSURES(r, r == 5)
{
  int a[2] = {0, 0};
  int *p = a + 1;
  set(p - 1);
  return a[0] + a[1];
}
int f_bad(void)
    CERASTES_ENSURES(r, r == 5)
{
  int a[2] = {0, 0};
  int *p = a + 1;
  set(p - 1);
  return a[1];
}
