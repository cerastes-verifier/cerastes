// expect: error permission @ L23
// mode: c23, c++20
// twin: tests/memory/range_struct_value_leaves_matrix.c
// Pins: 0065 item 11 (Flips X2; audit A2 issue 4): the twin of range_struct_value_leaves_matrix.c with the last cell of the matrix of structure pointers one past the range: `takes_m((struct M){{{p, p}, {p, &p[n]}}})` under `owns_range(p, n)`: the cell's explicit row (permission) at the call
// Pre-registered from record 0065 item 11 and the auditor's probe a2_matrix_past (build/m4.5e2/s4/audit-A2/: one permission at the call), before any run in this file: one permission at the marked line, both modes
#include <cerastes.h>

struct P {
  int x;
  int y;
};

struct M {
  struct P *m[2][2];
};

void takes_m(struct M m) CERASTES_ENSURES(true);

void matrix_past(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  takes_m((struct M){{{p, p}, {p, &p[n]}}});  // <- here
}
