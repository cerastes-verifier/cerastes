// expect: error postcondition @ L20
// expect: error postcondition @ L30
// mode: c23, c++20
// twin: tests/memory/ptr_step_member.c
// Pins: 0065 item 6: a wrong claim after a step of a pointer member, through a structure pointer (ps->p++) and by name (s.p++): each postcondition fails at the return
// Pre-registered from record 0065 item 6 (Part B; the wrong-value functions are those of ptr_step_value_wrong.c, split per positive for the harness's twin rule), before any run on the joined build
#include <cerastes.h>
struct S {
  int *p;
};

int ps_wrong(void)
    CERASTES_ENSURES(r, r == 3)
{
  int a[3] = {1, 2, 3};
  struct S s;
  s.p = a;
  struct S *ps = &s;
  ps->p++;
  return *s.p;  // <- here
}

int s_wrong(void)
    CERASTES_ENSURES(r, r == 3)
{
  int a[3] = {1, 2, 3};
  struct S s;
  s.p = a;
  s.p++;
  return *s.p;  // <- here
}
