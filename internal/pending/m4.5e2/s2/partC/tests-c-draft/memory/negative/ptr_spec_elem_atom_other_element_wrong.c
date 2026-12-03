// expect: error permission @ L12
// mode: c23, c++20
// twin: tests/memory/ptr_spec_elem_atom_get_set.c
// Pins: 0065 item 9: the atom is ONE element: reading its neighbour `p[i - 1]` (the room is stated: `1 <= i`, so the bound row holds) needs a permission the function does not hold
// Pre-registered from record 0065 items 8 to 10 (Part C, session 2 draft), before any run: one permission at the read UNSURE: one error (bound row holds by `1 <= i` and `offset_of(p) >= 0`)
#include <cerastes.h>

int prev(int *p, int i)
    CERASTES_REQUIRES(cerastes_owns(p[i]) && 1 <= i)
    CERASTES_ENSURES(r, cerastes_owns(p[i]))
{
  return p[i - 1];  // <- here
}
