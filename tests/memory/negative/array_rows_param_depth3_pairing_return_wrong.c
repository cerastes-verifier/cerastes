// expect: error permission @ L13
// mode: c23, c++20
// twin: tests/memory/array_rows_param_depth3_pairing_return.c
// Pins: a row's cell returned with `owns(*r)` beside the `owns_range` of the matrices that hold it: the two places overlap
// Pre-registered (M4.8 session 1, pairs) from the outcomes that audit A3 of M4.5e1e2 measured for its probe p1d_expr_return.c, before this file's first run
#include <cerastes.h>

int *pick_in(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 0)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && cerastes_owns(*r))
{
  (void)n;
  return &a[0][1][2];
}
