// expect: error out-of-bounds @ L18
// expect: error permission @ L27
// expect: error postcondition @ L36
// expect: error postcondition @ L45
// mode: c23, c++20
// twin: tests/memory/ptr_arith_global_rows.c
// Pins: 0065 item 2 (audit A2, finding 3): the widening on a row of a global matrix, folded to an address constant that the front end spells from its rebuilt expression: gm[0] + 4 on rows of three elements is past the end of row 0 although its bytes land inside gm (the front end's byte offset 16 is gm[1][1]; cerastes bounds against the row): out-of-bounds at the initializer (the auditor's w01; no #170-D, the offset is inside the object); gm[0] + 3 is one past the end of the row, formed and then read through: permission (w03: no element is there; the message says the object it points to may have ended until Flips P's clause); and the wrong twins of the positive file, the postcondition claims the wrong element (w17)
// Pre-registered from the auditor's probes w01, w03 and w17 (both modes), before any run on the recomposed joined build
#include <cerastes.h>

int ga[4];
int gm[2][3];

int cross_row(void)
    CERASTES_REQUIRES(cerastes_owns(gm))
    CERASTES_ENSURES(r, cerastes_owns(gm))
{
  int *q = gm[0] + 4;  // <- here
  return *q;
}

int one_past_row(void)
    CERASTES_REQUIRES(cerastes_owns(gm))
    CERASTES_ENSURES(r, cerastes_owns(gm) && r == gm[1][0])
{
  int *q = gm[0] + 3;
  return *q;  // <- here
}

int via_array_wrong(void)
    CERASTES_REQUIRES(cerastes_owns(ga))
    CERASTES_ENSURES(r, cerastes_owns(ga) && r == 5)
{
  int *q = ga + 2;
  *q = 5;
  return ga[1];  // <- here
}

int via_row_wrong(void)
    CERASTES_REQUIRES(cerastes_owns(gm))
    CERASTES_ENSURES(r, cerastes_owns(gm) && r == 9)
{
  int *e = gm[1] + 2;
  *e = 9;
  return gm[0][2];  // <- here
}
