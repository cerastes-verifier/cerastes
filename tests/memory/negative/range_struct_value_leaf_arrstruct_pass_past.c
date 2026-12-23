// expect: error permission @ L28
// mode: c23, c++20
// twin: tests/memory/range_struct_value_leaves_arrstruct.c
// Pins: 0065 item 11 (Flips X2; audit A2 issue 4): the twin of range_struct_value_leaves_arrstruct.c with the second element's pointer leaf of an array member of structures one past the range, PASSED: `tb((struct B){{{p, 0}, {&p[n], 1}}})` under `owns_range(p, n)`: the leaf's explicit row (permission) at the call. The return is in its own file (range_struct_value_leaf_arrstruct_return_past.c), so each file fails at ONE line
// Pre-registered from record 0065 item 11 and the auditor's probe a2_arrstruct_past (build/m4.5e2/s4/audit-A2/: permission at the call and at the return; this file keeps the call only), before any run in this file: one permission at the marked line, both modes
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

void pass_past(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  tb((struct B){{{p, 0}, {&p[n], 1}}});  // <- here
}
