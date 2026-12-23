// expect: error permission @ L23
// mode: c23, c++20
// twin: tests/memory/range_struct_value_leaves_array.c
// Pins: 0065 item 11 (Flips X2): the twin of range_struct_value_leaves_array.c with the second element of an array member of structure pointers one past the range: `takes((struct A){{p, &p[n]}})` under `owns_range(p, n)`: the element's explicit row (permission) at the call
// Pre-registered from record 0065 item 11 and the il-analyst's probe x2_array_past (build/m4.5e2/s4/il/x2/: one permission at the call), before any run in this file: one permission at the marked line, both modes
#include <cerastes.h>

struct P {
  int x;
  int y;
};

struct A {
  struct P *a[2];
};

void takes(struct A a) CERASTES_ENSURES(true);

void array_past(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  takes((struct A){{p, &p[n]}});  // <- here
}
