// expect: error permission @ L22
// expect: error out-of-bounds @ L27
// expect: error postcondition @ L36
// mode: c23, c++20
// twin: tests/memory/ptr_arith_member_widen.c
// Pins: 0065 item 2 (audit A2, finding 3): the widening on an array member of a global structure: gs.a + 2 is one past the end of the member, formed and then read through: permission (the auditor's w10: the next bytes are gs.y, but no element of gs.a is there; the message says the object it points to may have ended until Flips P's clause); gs.a + 3 is past the end of the member, folded to an address constant spelled from its rebuilt expression: out-of-bounds at the initializer (w11; the offset 12 is the end of the structure, so the front end prints no #170-D). a wrong postcondition on the positive's step back (it names a[0]), postcondition at the return. Only a structure global here: see the twin's Pins on the lint
// Pre-registered from the auditor's probes w10 and w11 (both modes), before any run on the recomposed joined build
#include <cerastes.h>

struct S {
  int a[2];
  int y;
};

struct S gs;

int one_past_member(void)
    CERASTES_REQUIRES(cerastes_owns(gs))
    CERASTES_ENSURES(r, cerastes_owns(gs) && r == gs.y)
{
  int *q = gs.a + 2;
  return *q;  // <- here
}

int *past_member(void)
{
  int *q = gs.a + 3;  // <- here
  return q;
}

int last_wrong(void)
    CERASTES_REQUIRES(cerastes_owns(gs))
    CERASTES_ENSURES(r, cerastes_owns(gs) && r == gs.a[0])
{
  int *q = gs.a + 2;
  return *(q - 1);  // <- here
}
