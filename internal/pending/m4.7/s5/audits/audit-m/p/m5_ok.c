#include "common.h"
typedef int *maker(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r) && *r == 5);

static int *impl_s(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r) && *r == 5)
{
  static struct two s;
  s.a = 5;
  s.b = 7;
  return &s.a;
}

static int *impl_g(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r) && *r == 5)
{
  static int g;
  g = 5;
  return &g;
}

int run(int k)
{
  maker *f = k ? impl_s : impl_g;
  int *q = f();
  CERASTES_CHECK(*q == 5);
  return *q;
}
