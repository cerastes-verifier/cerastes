// expect: error permission @ L13
// mode: c23, c++20
// twin: tests/memory/ptr_arith_deref_forms.c
// Pins: 0065 item 3 and the owner's 447: a plain *q on the pointer p + n (one past the end) keeps its rows: permission (the cell at offset n is not held), after the form passed its own rows
// Pre-registered from record 0065 item 3, before any run
#include <cerastes.h>

int past_q(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 < n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n))
{
  int *q = p + n;
  return *q;  // <- here
}
