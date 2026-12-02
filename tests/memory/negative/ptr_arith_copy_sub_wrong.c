// expect: error postcondition @ L27
// expect: error postcondition @ L36
// expect: error postcondition @ L46
// expect: error postcondition @ L55
// mode: c23, c++20
// twin: tests/memory/ptr_arith_copy_sub.c
// Pins: 0065 item 2 and audit round A finding 4: the wrong twins of ptr_arith_copy_sub.c, each claiming the other element's value: the copy through *(p - 1) of a local array is v[0], not v[1] (r == 3); the copy through *(p - 2) of a parameter's range is a[0], not a[2]; the store through *(p - 1) writes v[0], so v[1].x is not 7. the subscript copy of a structure with an array member, w = p[1], is v[1], so w.a[1] is 5, not 2 (the twin of the positive's copy_subscript_array_member). Each postcondition fails at the return
// Pre-registered from the auditor's probes t_copy_sub_bad.c, t_copy_sub_param_bad.c and t_store_sub_bad.c (postcondition at the return line, both modes, on e2-a01), before any run on the next joined build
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
    CERASTES_ENSURES(r, r == 3)
{
  struct P v[2] = {{1, 2}, {3, 4}};
  struct P *p = v + 1;
  struct P t = *(p - 1);
  return t.x;  // <- here
}

int copy_param(struct P *a)
    CERASTES_REQUIRES(cerastes_owns_range(a, 3))
    CERASTES_ENSURES(r, cerastes_owns_range(a, 3) && r == a[2].y)
{
  struct P *p = a + 2;
  struct P t = *(p - 2);
  return t.y;  // <- here
}

int store_local(void)
    CERASTES_ENSURES(r, r == 7)
{
  struct P v[2] = {{1, 2}, {3, 4}};
  struct P t = {7, 8};
  struct P *p = v + 1;
  *(p - 1) = t;
  return v[1].x;  // <- here
}

int copy_subscript_array_member(void)
    CERASTES_ENSURES(r, r == 2)
{
  struct Q v[2] = {{{1, 2}, 3}, {{4, 5}, 6}};
  struct Q *p = v;
  struct Q w = p[1];
  return w.a[1];  // <- here
}

