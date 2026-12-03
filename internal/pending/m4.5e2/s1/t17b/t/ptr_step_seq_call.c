// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 6 (audit round B, finding 5 (d)): the update of a pointer (and, as the integer analogue, of an int) whose operand is the RESULT of a call that changes the cell, written in two statements so that the order is fixed: the call first (int s = setp(pp, &a[1])), then the update (*pp += s): the cell holds the call's value and the step adds 0. The cell is reached through a pointer to it, by name with its address taken, as a global and as a member; the twin is tests/memory/negative/ptr_step_seq_call_wrong.c, where the call is inside the update: unsequenced. The callee setp has cerastes_live(q) so that its own store of q draws no lifetime row (the probe's setp had none), and returns it (ensures cerastes_live(q)): the first run, question 160, without the ensures reported lifetime at the end of k1, k2 and k4 (the amount of liveness the call took was not handed back)
// Pre-registered from the auditor's probe seq2.c with the call hoisted out of the update (not probed in that form), before any run on the recomposed joined build: verifies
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
    CERASTES_ENSURES(r, cerastes_owns(*pp) && cerastes_live(q) && *pp == q && r == 0)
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
    CERASTES_ENSURES(r, r == 2)
{
  int a[3] = {1, 2, 3};
  int *x = a;
  int **pp = &x;
  int s = setp(pp, &a[1]);
  *pp += s;
  return *x;
}

int k2_taken_by_name(void)
    CERASTES_ENSURES(r, r == 2)
{
  int a[3] = {1, 2, 3};
  int *x = a;
  int s = setp(&x, &a[1]);
  x += s;
  return *x;
}

int k3_global(void)
    CERASTES_REQUIRES(cerastes_owns(gp) && cerastes_owns(gx) && cerastes_owns(gy) && gx == 1 && gy == 2)
    CERASTES_ENSURES(r, cerastes_owns(gp) && cerastes_owns(gx) && cerastes_owns(gy) && r == 2)
{
  gp = &gx;
  int s = setg();
  gp += s;
  return *gp;
}

int k4_member(void)
    CERASTES_ENSURES(r, r == 2)
{
  int a[3] = {1, 2, 3};
  struct H h;
  h.p = a;
  int s = setp(&h.p, &a[1]);
  h.p += s;
  return *h.p;
}

int k5_int(void)
    CERASTES_ENSURES(r, r == 5)
{
  int x = 1;
  int *p = &x;
  int s = seti(p);
  *p += s;
  return x;
}

int k6_int_by_name(void)
    CERASTES_ENSURES(r, r == 5)
{
  int x = 1;
  int s = seti(&x);
  x += s;
  return x;
}
