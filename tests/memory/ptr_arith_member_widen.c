// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 2 (audit A2, finding 3: invariant 2 for the widening on an array member of a global structure): gs.a + 2 formed (one past the end of the member, folded to an address constant) and stepped back to read the last element, and gs.a + 1 read; the programs whose wrong twins are in tests/memory/negative/ptr_arith_member_widen_wrong.c (the auditor's w10 and w11). This file declares no int array global: a structure global with an array member and an int array global in one file are refused by the Viper lint whatever the code (the type witness gap of record 0064 item 17, S9)
// Pre-registered from record 0065 item 2 and the auditor's probes w10 and w11 (their forms read back), before any run on the recomposed joined build: verifies
#include <cerastes.h>

struct S {
  int a[2];
  int y;
};

struct S gs;

int last_via_one_past(void)
    CERASTES_REQUIRES(cerastes_owns(gs))
    CERASTES_ENSURES(r, cerastes_owns(gs) && r == gs.a[1])
{
  int *q = gs.a + 2;
  return *(q - 1);
}

int last_via_plus_one(void)
    CERASTES_REQUIRES(cerastes_owns(gs))
    CERASTES_ENSURES(r, cerastes_owns(gs) && r == gs.a[1])
{
  int *q = gs.a + 1;
  return *q;
}
