// audit B probe (C++): decltype is unevaluated; c1 claims the true value, w1 a wrong one
#include <cerastes.h>

int c1_decltype()
    CERASTES_ENSURES(r, r == 1)
{
  int a[3] = {1, 2, 3};
  int *p = a;
  decltype(p++) q = p;
  return *q + *p - 1;
}

int w1_decltype()
    CERASTES_ENSURES(r, r == 2)
{
  int a[3] = {1, 2, 3};
  int *p = a;
  decltype(p++) q = p;
  return *q + *p - 1;
}
