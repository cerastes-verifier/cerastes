// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 6: the six update forms on a pointer member of a structure, through a structure pointer (ps->p) and on the local structure's own leaf (s.p)
// Pre-registered from record 0065 item 6, before any run: verifies
#include <cerastes.h>

struct S {
  int *p;
};

int ps_inc_post(void)
    CERASTES_ENSURES(r, r == 2)
{
  int a[3] = {1, 2, 3};
  struct S s;
  s.p = a;
  struct S *ps = &s;
  ps->p++;
  return *s.p;
}

int ps_inc_pre(void)
    CERASTES_ENSURES(r, r == 2)
{
  int a[3] = {1, 2, 3};
  struct S s;
  s.p = a;
  struct S *ps = &s;
  ++ps->p;
  return *s.p;
}

int ps_dec_post(void)
    CERASTES_ENSURES(r, r == 2)
{
  int a[3] = {1, 2, 3};
  struct S s;
  s.p = a + 2;
  struct S *ps = &s;
  ps->p--;
  return *s.p;
}

int ps_dec_pre(void)
    CERASTES_ENSURES(r, r == 2)
{
  int a[3] = {1, 2, 3};
  struct S s;
  s.p = a + 2;
  struct S *ps = &s;
  --ps->p;
  return *s.p;
}

int ps_add(void)
    CERASTES_ENSURES(r, r == 3)
{
  int a[3] = {1, 2, 3};
  struct S s;
  s.p = a;
  struct S *ps = &s;
  ps->p += 2;
  return *s.p;
}

int ps_sub(void)
    CERASTES_ENSURES(r, r == 1)
{
  int a[3] = {1, 2, 3};
  struct S s;
  s.p = a + 2;
  struct S *ps = &s;
  ps->p -= 2;
  return *s.p;
}

int s_inc_post(void)
    CERASTES_ENSURES(r, r == 2)
{
  int a[3] = {1, 2, 3};
  struct S s;
  s.p = a;
  s.p++;
  return *s.p;
}

int s_inc_pre(void)
    CERASTES_ENSURES(r, r == 2)
{
  int a[3] = {1, 2, 3};
  struct S s;
  s.p = a;
  ++s.p;
  return *s.p;
}

int s_dec_post(void)
    CERASTES_ENSURES(r, r == 2)
{
  int a[3] = {1, 2, 3};
  struct S s;
  s.p = a + 2;
  s.p--;
  return *s.p;
}

int s_dec_pre(void)
    CERASTES_ENSURES(r, r == 2)
{
  int a[3] = {1, 2, 3};
  struct S s;
  s.p = a + 2;
  --s.p;
  return *s.p;
}

int s_add(void)
    CERASTES_ENSURES(r, r == 3)
{
  int a[3] = {1, 2, 3};
  struct S s;
  s.p = a;
  s.p += 2;
  return *s.p;
}

int s_sub(void)
    CERASTES_ENSURES(r, r == 1)
{
  int a[3] = {1, 2, 3};
  struct S s;
  s.p = a + 2;
  s.p -= 2;
  return *s.p;
}
