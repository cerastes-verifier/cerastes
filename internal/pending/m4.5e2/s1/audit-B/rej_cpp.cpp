// audit B probe (C++): forms that must be rejected
#include <cerastes.h>

int r1_bool_plus(int *p)
{
  bool b = false;
  b += p;
  return b ? 1 : 0;
}

int r2_ref_to_pre()
{
  int a[3] = {1, 2, 3};
  int *p = a;
  int *&rp = ++p;
  rp++;
  return *p;
}

int r3_addr_of_pre()
{
  int a[3] = {1, 2, 3};
  int *p = a;
  int **pp = &++p;
  (void)pp;
  return 0;
}

int r4_void_cast_add()
{
  int a[3] = {1, 2, 3};
  void *vp = a;
  vp = (char *)vp + 1;
  return 0;
}

int r5_bool_member(int *p)
{
  struct { bool b; } s;
  s.b = false;
  s.b += p;
  return 0;
}
