// audit B probe: a compound update beside a call that writes the same cell; each function claims the
// value cerastes would give if it read the cell BEFORE the call (C: unspecified order; C++17: E2 before E1)
#include <cerastes.h>
#include <stddef.h>

struct H {
  int *p;
};

static int gx = 1;
static int gy = 2;
static int *gp = NULL;

int setp(int **pp, int *q)
    CERASTES_REQUIRES(cerastes_owns(*pp))
    CERASTES_ENSURES(r, cerastes_owns(*pp) && *pp == q && r == 0)
{
  *pp = q;
  return 0;
}

int setg(void)
    CERASTES_REQUIRES(cerastes_owns(gp))
    CERASTES_ENSURES(r, cerastes_owns(gp) && gp == &gy && r == 0)
{
  gp = &gy;
  return 0;
}

int seti(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(r, cerastes_owns(*p) && *p == 5 && r == 0)
{
  *p = 5;
  return 0;
}

int k1_cell(void)
    CERASTES_ENSURES(r, r == 1)
{
  int a[3] = {1, 2, 3};
  int *x = a;
  int **pp = &x;
  *pp += setp(pp, &a[1]);
  return *x;
}

int k2_taken_by_name(void)
    CERASTES_ENSURES(r, r == 1)
{
  int a[3] = {1, 2, 3};
  int *x = a;
  x += setp(&x, &a[1]);
  return *x;
}

int k3_global(void)
    CERASTES_REQUIRES(cerastes_owns(gp) && cerastes_owns(gx) && cerastes_owns(gy) && gx == 1 && gy == 2)
    CERASTES_ENSURES(r, cerastes_owns(gp) && cerastes_owns(gx) && cerastes_owns(gy) && r == 1)
{
  gp = &gx;
  gp += setg();
  return *gp;
}

int k4_member(void)
    CERASTES_ENSURES(r, r == 1)
{
  int a[3] = {1, 2, 3};
  struct H h;
  h.p = a;
  h.p += setp(&h.p, &a[1]);
  return *h.p;
}

int k5_int(void)
    CERASTES_ENSURES(r, r == 1)
{
  int x = 1;
  int *p = &x;
  *p += seti(p);
  return x;
}

int k6_int_by_name(void)
    CERASTES_ENSURES(r, r == 1)
{
  int x = 1;
  x += seti(&x);
  return x;
}

int k7_post_beside_call(void)
    CERASTES_ENSURES(r, r == 1)
{
  int a[3] = {1, 2, 3};
  int *x = a;
  int *w = x++;
  int z = setp(&x, &a[0]) + *w;
  return z;
}
