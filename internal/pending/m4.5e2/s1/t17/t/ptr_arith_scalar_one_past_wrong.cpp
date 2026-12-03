// expect: error permission @ L18
// expect: error out-of-bounds @ L23
// expect: frontend-warning pointer_outside_base_object @ L23
// mode: c++20
// twin: tests/memory/ptr_arith_scalar_one_past.cpp
// Pins: 0065 item 2 (audit A2, finding 3): the widening on a scalar base: &g + 1 is one past the object, formed and then read through: permission (the auditor's w12: no element is there; the message says the object it points to may have ended until Flips P's clause); &g + 2 is past it, folded to an address constant spelled from its rebuilt expression ((&g) + 2): out-of-bounds at the initializer (w13), with the front end's #170-D (pointer_outside_base_object) as a frontend-warning row. C++ only, as in the probes
// Pre-registered from the auditor's probes w12 and w13, before any run on the recomposed joined build
#include <cerastes.h>

int g;
int h;

int one_past_scalar(void)
    CERASTES_REQUIRES(cerastes_owns(g) && cerastes_owns(h))
    CERASTES_ENSURES(r, cerastes_owns(g) && cerastes_owns(h) && r == h)
{
  int *e = &g + 1;
  return *e;  // <- here
}

int *past_scalar(void)
{
  int *e = &g + 2;  // <- here
  return e;
}
