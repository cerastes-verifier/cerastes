// expect: error precondition @ L20
// expect: native-ok
// mode: c23, c++20
// twin: tests/memory/lemma_call_cell_argument.c
// Pins: 0074 item 18 (the lemma's precondition): the cell is held but its value is not known to be non-negative, so the lemma's `requires v >= 0` fails: one error, `precondition`, at the ghost statement (probe cellarg/c3.c)
// Pre-registered from the orchestrator's round 4 (probes cellarg/c1.c to c5.c on frozen/l2b: the encoder writes a null row, a held row and an initialization row before the call), before any run of these files: one error `precondition` at the marked line
#include <cerastes.h>
#include <stdlib.h>

CERASTES_LEMMA(void lem(int v)
    CERASTES_REQUIRES(v >= 0)
    CERASTES_ENSURES(v >= 0)
{
})

int use([[maybe_unused]] int* p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  CERASTES_GHOST(lem(*p));  // <- here
  return 0;
}
