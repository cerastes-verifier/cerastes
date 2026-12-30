// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a pointer returned beside a range over matrices: a cell of another object, returned with `owns(*r)` while the
// matrices are kept
// Pre-registered (M4.8 session 1, pairs) from the outcomes that audit A3 of M4.5e1e2 measured for its probe p1d_expr_return.c, before this file's first run
#include <cerastes.h>

int *pick_out([[maybe_unused]] int a[][2][3], int n, int *q)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && cerastes_owns(*q) && n > 0)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && cerastes_owns(*r) && r == q)
{
  (void)n;
  return q;
}
