// expect: error permission @ L20
// expect: native-ok
// mode: c23, c++20
// twin: tests/memory/lemma_call_cell_argument.c
// Pins: 0074 item 18 (the cell not held): the function requires `p != NULL` only, so the cell `*p` read in the call's argument is not held: one error, `permission`, at the ghost statement
// Pre-registered from the orchestrator's round 4 (probes cellarg/c1.c to c5.c on frozen/l2b: the encoder writes a null row, a held row and an initialization row before the call), before any run of these files: one error `permission` at the marked line (the held row of the argument's cell). UNSURE: the category (`permission`, as the orchestrator's brief says); the `ensures` is `p != NULL` so that no second error stands at the function's end
#include <cerastes.h>
#include <stdlib.h>

CERASTES_LEMMA(void lem(int v)
    CERASTES_REQUIRES(v >= 0)
    CERASTES_ENSURES(v >= 0)
{
})

int use([[maybe_unused]] int* p)
    CERASTES_REQUIRES(p != NULL)
    CERASTES_ENSURES(p != NULL)
{
  CERASTES_GHOST(lem(*p));  // <- here
  return 0;
}
