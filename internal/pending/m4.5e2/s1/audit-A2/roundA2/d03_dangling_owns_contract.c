#include <cerastes.h>
int *g(void)
    CERASTES_ENSURES(r, cerastes_owns(*r))
{
  int a[3] = {1, 2, 3};
  int *e = a + 3;
  return e - 1;
}
int f(void)
{
  int *r = g();
  return *r;
}
