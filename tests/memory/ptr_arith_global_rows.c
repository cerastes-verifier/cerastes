// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 2 (audit A2, finding 3: invariant 2 for the widening on a base other than a 1-D global array): stores through ga + 2 (a 1-D global), gm[1] + 2 (a row of a global matrix, the element before the end of the row) and gm[1] + 3 - 3 (one past the end of the row, stepped back) with the value read back; the program of the auditor's w16, whose wrong twin is tests/memory/negative/ptr_arith_global_rows_wrong.c
// Pre-registered from record 0065 item 2 and the auditor's probe w16 (verified, both modes), before any run on the recomposed joined build: verifies
#include <cerastes.h>

int ga[4];
int gm[2][3];

int via_array(void)
    CERASTES_REQUIRES(cerastes_owns(ga))
    CERASTES_ENSURES(r, cerastes_owns(ga) && r == 5)
{
  int *q = ga + 2;
  *q = 5;
  return ga[2];
}

int via_row(void)
    CERASTES_REQUIRES(cerastes_owns(gm))
    CERASTES_ENSURES(r, cerastes_owns(gm) && r == 9)
{
  int *e = gm[1] + 2;
  *e = 9;
  return gm[1][2];
}

int via_row_end(void)
    CERASTES_REQUIRES(cerastes_owns(gm))
    CERASTES_ENSURES(r, cerastes_owns(gm) && r == 4)
{
  int *e = gm[1] + 3;
  int *d = e - 3;
  *d = 4;
  return gm[1][0];
}
