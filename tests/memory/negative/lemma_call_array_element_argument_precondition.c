// expect: error precondition @ L19
// expect: native-ok
// mode: c23, c++20
// twin: tests/memory/lemma_call_array_element_argument.c
// Pins: 0074 item 18 (twin of `lemma_call_array_element_argument.c`): the element holds -1, so the lemma's `requires v >= 0` fails at the ghost statement: one error, `precondition`
// Pre-registered from the orchestrator's round 4 (probes cellarg/c1.c to c5.c on frozen/l2b: the encoder writes a null row, a held row and an initialization row before the call), before any run of these files: one error `precondition` at the marked line
#include <cerastes.h>
#include <stdlib.h>

CERASTES_LEMMA(void lem(int v)
    CERASTES_REQUIRES(v >= 0)
    CERASTES_ENSURES(v >= 0)
{
})

int use(void)
{
  int a[2] = {-1, 2};
  CERASTES_GHOST(lem(a[0]));  // <- here
  return a[1];
}
