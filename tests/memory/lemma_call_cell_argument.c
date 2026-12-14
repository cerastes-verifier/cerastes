// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 item 18 (a cell read in a lemma call's argument): `CERASTES_GHOST(lem(*p))` where the caller holds `cerastes_owns(*p)` and `*p >= 0`: the argument reads the cell, so the encoder checks that `p` is not null, that the cell is held and that it is initialized, and the lemma's precondition `v >= 0` follows from the caller's. Twins: `negative/lemma_call_cell_argument_not_held.c` (the cell not held), `..._precondition.c` (the lemma's precondition), `..._uninitialized.c` (a malloc'd cell)
// Pre-registered from the orchestrator's round 4 (probes cellarg/c1.c to c5.c on frozen/l2b: the encoder writes a null row, a held row and an initialization row before the call), before any run of these files: verifies in both modes (probe cellarg/c1.c verified on frozen/l2b)
#include <cerastes.h>
#include <stdlib.h>

CERASTES_LEMMA(void lem(int v)
    CERASTES_REQUIRES(v >= 0)
    CERASTES_ENSURES(v >= 0)
{
})

int use([[maybe_unused]] int* p)
    CERASTES_REQUIRES(cerastes_owns(*p) && *p >= 0)
    CERASTES_ENSURES(cerastes_owns(*p))
{
  CERASTES_GHOST(lem(*p));
  return 0;
}
