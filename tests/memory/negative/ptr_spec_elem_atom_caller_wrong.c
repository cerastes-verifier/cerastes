// expect: error permission @ L19
// mode: c23, c++20
// twin: tests/memory/ptr_spec_elem_atom_get_set.c
// Pins: 0065 item 9: the caller owns [0, n) and lends element n, one past its range, to a callee whose element atom is `owns(p[i])`
// Pre-registered from record 0065 items 8 to 10 (Part C, session 2 draft), before any run: one permission at the call UNSURE: one or two errors at the call (a bound row may add `out-of-bounds`)
#include <cerastes.h>

void set_at(int *p, int i, int v)
    CERASTES_REQUIRES(cerastes_owns(p[i]) && 0 <= i)
    CERASTES_ENSURES(cerastes_owns(p[i]) && p[i] == v)
{
  p[i] = v;
}

int use(int *q, int n)
    CERASTES_REQUIRES(cerastes_owns_range(q, n) && 3 <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(q, n))
{
  set_at(q, n, 5);  // <- here
  return 0;
}
