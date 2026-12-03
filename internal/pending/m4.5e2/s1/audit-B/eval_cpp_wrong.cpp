// audit B probe (C++): unevaluated operands; each function claims the true value (each should fail)
#include <cerastes.h>

int c1_decltype()
    CERASTES_ENSURES(r, r == 2)
{
  int a[3] = {1, 2, 3};
  int *p = a;
  decltype(p++) q = p;
  return *q + *p - 1;
}

int c2_noexcept()
    CERASTES_ENSURES(r, r == 2)
{
  int a[3] = {1, 2, 3};
  int *p = a;
  bool b = noexcept(p++);
  (void)b;
  return *p;
}

int c3_sizeof()
    CERASTES_ENSURES(r, r == 2)
{
  int a[3] = {1, 2, 3};
  int *p = a;
  unsigned long s = sizeof(++p);
  (void)s;
  return *p;
}
