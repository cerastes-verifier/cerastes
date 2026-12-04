// expect: error permission @ L20
// mode: c23, c++20
// twin: tests/memory/ptr_spec_elem_atom_zero.c
// Pins: 0065 item 9 (audit round C-a, finding 10): the twin of the positive's caller with `1 <= n` dropped: the caller may own an EMPTY range, so element 0 may not be there to lend, and the call fails for lack of permission at the call
// Pre-registered from audit round C-a (finding 10), before any run: one permission at the call. UNSURE: the category (permission, as ptr_spec_elem_atom_caller_wrong.c) and a second error at the call (an out-of-bounds row)
#include <cerastes.h>

void set_first(int *p, int v)
    CERASTES_REQUIRES(cerastes_owns(p[0]))
    CERASTES_ENSURES(cerastes_owns(p[0]) && p[0] == v)
{
  p[0] = v;
}

int use_first(int *q, int n)
    CERASTES_REQUIRES(cerastes_owns_range(q, n))
    CERASTES_ENSURES(r, cerastes_owns_range(q, n))
{
  (void)n;
  set_first(q, 7);  // <- here
  return 0;
}
