// audit B probe (C++): the lvalue forms the encoder accepts; f5/f6/f7 claim the true value, w5/w6/w7 a wrong one
#include <cerastes.h>

int f5_deref_pre()
    CERASTES_ENSURES(r, r == 7)
{
  int a[3] = {1, 2, 3};
  int *p = a;
  *++p = 7;
  return a[1];
}

int f6_subscript_compound()
    CERASTES_ENSURES(r, r == 9)
{
  int a[3] = {1, 2, 3};
  int *p = a;
  (p += 1)[1] = 9;
  return a[2];
}

int f7_deref_compound_value()
    CERASTES_ENSURES(r, r == 3)
{
  int a[3] = {1, 2, 3};
  int *p = a;
  int v = *(p += 2);
  return v;
}

int w5_deref_pre()
    CERASTES_ENSURES(r, r == 7)
{
  int a[3] = {1, 2, 3};
  int *p = a;
  *++p = 7;
  return a[0];
}

int w6_subscript_compound()
    CERASTES_ENSURES(r, r == 9)
{
  int a[3] = {1, 2, 3};
  int *p = a;
  (p += 1)[1] = 9;
  return a[1];
}

int w7_deref_compound_value()
    CERASTES_ENSURES(r, r == 1)
{
  int a[3] = {1, 2, 3};
  int *p = a;
  int v = *(p += 2);
  return v;
}
