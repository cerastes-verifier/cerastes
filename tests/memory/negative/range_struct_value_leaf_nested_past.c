// expect: error permission @ L29
// mode: c23, c++20
// twin: tests/memory/range_struct_value_leaves.c
// Pins: 0065 item 11 (question 499, Flips X2): the twin of range_struct_value_leaves.c with the pointer leaf NESTED one structure deeper (struct O {int a; struct H in;}): `takes((struct O){1, {&p[n], 0}})` under `owns_range(p, n)`: the same explicit row at the call (a leaf at any depth of a by-value structure)
// Pre-registered from record 0065 item 11 (Flips X2) and the il-analyst's probe x2_nested_past (build/m4.5e2/s4/il/x2/: exit 1 in both modes, one permission at the line), before any run in this file: one permission at the marked line, both modes
#include <cerastes.h>

struct P {
  int x;
  int y;
};

struct H {
  struct P *q;
  int k;
};

struct O {
  int a;
  struct H in;
};

void takes(struct O o) CERASTES_ENSURES(true);

void nested_past(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  takes((struct O){1, {&p[n], 0}});  // <- here
}
