// expect: error permission @ L24
// mode: c23, c++20
// twin: tests/memory/range_struct_value_leaves.c
// Pins: 0065 item 11 (question 499, Flips X2): the twin of range_struct_value_leaves.c with the pointer leaf of a structure passed by value in place one past the range: `takes((struct H){&p[n], 0})` under `owns_range(p, n)`: the leaf's explicit row (permission: "passes a pointer, which may point outside the structures this function holds") at the call; before Flips X2 the leaf was unchecked here (a listed limit)
// Pre-registered from record 0065 item 11 (Flips X2) and the il-analyst's probe x2_pass_past (build/m4.5e2/s4/il/x2/: exit 1 in both modes, one permission at the line), before any run in this file: one permission at the marked line, both modes
#include <cerastes.h>

struct P {
  int x;
  int y;
};

struct H {
  struct P *q;
  int k;
};

void takes(struct H h) CERASTES_ENSURES(true);

void pass_past(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  takes((struct H){&p[n], 0});  // <- here
}
