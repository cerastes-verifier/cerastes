// expect: error unsequenced @ L52
// expect: error unsequenced @ L61
// expect: error unsequenced @ L70
// expect: error unsequenced @ L80
// expect: error unsequenced @ L89
// expect: error unsequenced @ L97
// mode: c23, c++20
// twin: tests/memory/ptr_step_seq_call.c
// Pins: 0065 item 6 (audit round B, finding 5 (d)): the update of a cell beside a call that may change the same cell, written as one expression (*pp += setp(pp, &a[1]), x += setp(&x, ...), gp += setg(), h.p += setp(&h.p, ...), and the int analogues *p += seti(p), x += seti(&x)): the order of the read of the cell and of the call is unspecified in C (and E2 first in C++17), so cerastes reports it, at the update, as unsequenced; each function claims the value the cell would have if it were read before the call. The message says 'in an order C leaves unspecified' in C++ too (audit note 6)
// Pre-registered from the auditor's probe seq2.c (6 unsequenced rows, both modes; the probe's setp also drew a lifetime row at its own store, here removed by cerastes_live(q)), before any run on the recomposed joined build
#include <cerastes.h>
#include <stddef.h>

struct H {
  int *p;
};

static int gx = 1;
static int gy = 2;
static int *gp = NULL;

int setp(int **pp, int *q)
    CERASTES_REQUIRES(cerastes_owns(*pp) && cerastes_live(q))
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
