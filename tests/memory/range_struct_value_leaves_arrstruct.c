// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 11 (Flips X2; audit A2 issue 4): a structure whose member is an ARRAY OF STRUCTURES that have a pointer leaf (struct B {struct H hs[2];}, struct H {struct P *q; int k;}) passed and returned by value, every leaf in range: `{{{p, 0}, {p, 1}}}` named and `{{{p, 0}, {&p[0], 1}}}` in place passed, `{{{p, 0}, {p, 1}}}` returned, under `1 <= n`. The twins put `&p[n]` in the second element's leaf: negative/range_struct_value_leaf_arrstruct_pass_past.c (the call) and negative/range_struct_value_leaf_arrstruct_return_past.c (the return)
// Pre-registered from record 0065 item 11 and the auditor's probe a2_arrstruct (build/m4.5e2/s4/audit-A2/: verified), before any run in this file: verifies
#include <cerastes.h>

struct P {
  int x;
  int y;
};

struct H {
  struct P *q;
  int k;
};

struct B {
  struct H hs[2];
};

void tb(struct B b) CERASTES_ENSURES(true);

void pass_ok(struct P *p, [[maybe_unused]] int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && n >= 1)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  struct B b = {{{p, 0}, {p, 1}}};
  tb(b);
  tb((struct B){{{p, 0}, {&p[0], 1}}});
}

struct B give_ok(struct P *p, [[maybe_unused]] int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && n >= 1)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n))
{
  struct B b = {{{p, 0}, {p, 1}}};
  return b;
}
