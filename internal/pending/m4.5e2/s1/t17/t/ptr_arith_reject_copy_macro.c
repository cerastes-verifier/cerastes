// expect: rejected cerastes-unsupported_expression @ L22
// expect: rejected cerastes-unsupported_expression @ L31
// mode: c23, c++20
// twin: tests/memory/ptr_arith_copy_sub.c
// Pins: 0065 item 2 (question 480; audit A2, finding 1 (a)): the rejection of a structure copy with an array member from *(p - k) or *(p + k) also holds when a macro writes the source: struct Q t = PREV(p) with PREV(p) as (*((p) - 1)) (the auditor's c16), and NEXT(p) as (*((p) + 1)); the expression is wrapped for the report of the macro's use, and the rule looks through that wrapper. Rejected at the line of the use, unsupported_expression. NOT pinned here: the copy through a pointer local (r = p - 1; t = *r;): it verifies, and the Viper lint refuses it (listed for S9, the type witness and slot rule)
// Pre-registered from the auditor's probes c16 and c19 and edg-backend's fix (coming), before any run on a build that holds the fix: rejected
#include <cerastes.h>

struct Q {
  int a[2];
  int k;
};

#define PREV(p) (*((p) - 1))
#define NEXT(p) (*((p) + 1))

int copy_macro_sub(void)
    CERASTES_ENSURES(r, r == 2)
{
  struct Q v[2] = {{{1, 2}, 3}, {{4, 5}, 6}};
  struct Q *p = v + 1;
  struct Q t = PREV(p);  // <- here
  return t.a[1];
}

int copy_macro_add(void)
    CERASTES_ENSURES(r, r == 5)
{
  struct Q v[2] = {{{1, 2}, 3}, {{4, 5}, 6}};
  struct Q *p = v;
  struct Q w = NEXT(p);  // <- here
  return w.a[1];
}
