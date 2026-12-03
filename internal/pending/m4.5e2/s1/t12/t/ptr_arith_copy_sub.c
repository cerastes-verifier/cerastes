// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 2 and audit round A finding 4 (the stable() form fix and the structure store through a Sub element): a structure copied from *(p - k) and a structure stored through *(p - k), the structure having NO array member (and, for contrast with the rejected *(p + 1) and *(p - 1) copies of tests/memory/negative/ptr_arith_reject_copy_array_member.c, the subscript copy w = p[1] of a structure WITH an array member, which verifies), over a local array of structures and over a pointer parameter under owns_range; the copy reads the element p - k points at (v[0], a[0]) and the store writes it (v[0])
// Pre-registered from the auditor's probes t_copy_sub_ok.c, t_copy_sub_param_ok.c and t_store_sub_ok.c (verified in both modes on e2-a01), before any run on the next joined build: verifies
#include <cerastes.h>

struct P {
  int x;
  int y;
};

struct Q {
  int a[2];
  int k;
};

int copy_local(void)
    CERASTES_ENSURES(r, r == 1)
{
  struct P v[2] = {{1, 2}, {3, 4}};
  struct P *p = v + 1;
  struct P t = *(p - 1);
  return t.x;
}

int copy_param(struct P *a)
    CERASTES_REQUIRES(cerastes_owns_range(a, 3))
    CERASTES_ENSURES(r, cerastes_owns_range(a, 3) && r == a[0].y)
{
  struct P *p = a + 2;
  struct P t = *(p - 2);
  return t.y;
}

int store_local(void)
    CERASTES_ENSURES(r, r == 7)
{
  struct P v[2] = {{1, 2}, {3, 4}};
  struct P t = {7, 8};
  struct P *p = v + 1;
  *(p - 1) = t;
  return v[0].x;
}

int copy_subscript_array_member(void)
    CERASTES_ENSURES(r, r == 5)
{
  struct Q v[2] = {{{1, 2}, 3}, {{4, 5}, 6}};
  struct Q *p = v;
  struct Q w = p[1];
  return w.a[1];
}

