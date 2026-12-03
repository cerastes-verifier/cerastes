// audit B probe: C++ makes the prefix and compound forms lvalues; each function claims the C++ value
#include <cerastes.h>

int f1_pre_pre()
    CERASTES_ENSURES(r, r == 3)
{
  int a[3] = {1, 2, 3};
  int *p = a;
  ++(++p);
  return *p;
}

int f2_compound_compound()
    CERASTES_ENSURES(r, r == 3)
{
  int a[3] = {1, 2, 3};
  int *p = a;
  (p += 1) += 1;
  return *p;
}

int f3_pre_post()
    CERASTES_ENSURES(r, r == 3)
{
  int a[3] = {1, 2, 3};
  int *p = a;
  (++p)++;
  return *p;
}

int f4_assign_to_pre()
    CERASTES_ENSURES(r, r == 1)
{
  int a[3] = {1, 2, 3};
  int *p = a;
  int *q = a;
  ++p = q;
  return *p;
}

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

int f7_pre_of_cell()
    CERASTES_ENSURES(r, r == 3)
{
  int a[3] = {1, 2, 3};
  int *q = a;
  int **pp = &q;
  ++(++*pp);
  return *q;
}

int f8_compound_then_post()
    CERASTES_ENSURES(r, r == 2)
{
  int a[3] = {1, 2, 3};
  int *p = a;
  int *w = (p += 1)++;
  return *w;
}
