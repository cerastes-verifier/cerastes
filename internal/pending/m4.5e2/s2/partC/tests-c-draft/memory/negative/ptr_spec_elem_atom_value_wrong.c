// expect: error postcondition @ L13
// mode: c23, c++20
// twin: tests/memory/ptr_spec_elem_atom_get_set.c
// Pins: 0065 item 9: the element atom's value is observed in the ensures: the body stores `v` but the ensures says 0
// Pre-registered from record 0065 items 8 to 10 (Part C, session 2 draft), before any run: one postcondition at the closing brace
#include <cerastes.h>

void set_at(int *p, int i, int v)
    CERASTES_REQUIRES(cerastes_owns(p[i]) && 0 <= i)
    CERASTES_ENSURES(cerastes_owns(p[i]) && p[i] == 0)
{
  p[i] = v;
}  // <- here
