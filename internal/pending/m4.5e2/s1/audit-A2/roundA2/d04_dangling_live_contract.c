#include <cerastes.h>
int *g(void)
    CERASTES_ENSURES(r, cerastes_live(r))
{
  int a[3] = {1, 2, 3};
  int *q = &a[1];
  return q;
}
int f(void)
{
  int *r = g();
  return *r;
}
