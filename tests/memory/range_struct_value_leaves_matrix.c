// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 11 (Flips X2; audit A2 issue 4): a structure whose member is a MATRIX of structure pointers (struct M {struct P *m[2][2];}) passed by value, every cell of the matrix a leaf in range: `{{{p, p}, {p, p}}}` as a named local and `{{{p, p}, {p, &p[0]}}}` in place under `1 <= n`: each cell's explicit permission row holds at the call. The twin puts `&p[n]` in the last cell: negative/range_struct_value_leaf_matrix_past.c
// Pre-registered from record 0065 item 11 and the auditor's probe a2_matrix (build/m4.5e2/s4/audit-A2/: verified), before any run in this file: verifies
#include <cerastes.h>

struct P {
  int x;
  int y;
};

struct M {
  struct P *m[2][2];
};

void takes_m(struct M m) CERASTES_ENSURES(true);

void matrix_ok(struct P *p, [[maybe_unused]] int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && n >= 1)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  struct M mm = {{{p, p}, {p, p}}};
  takes_m(mm);
  takes_m((struct M){{{p, p}, {p, &p[0]}}});
}
