// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 item 18: an element of a local array in a lemma call's argument (`lem(a[0])`): the element is read where the call stands, and the lemma's precondition holds for the initial value 1. Twin: `negative/lemma_call_array_element_argument_precondition.c` (an element that is negative)
// Pre-registered from the orchestrator's round 4 (probes cellarg/c1.c to c5.c on frozen/l2b: the encoder writes a null row, a held row and an initialization row before the call), before any run of these files: verifies in both modes (probe cellarg/c2.c verified on frozen/l2b)
#include <cerastes.h>
#include <stdlib.h>

CERASTES_LEMMA(void lem(int v)
    CERASTES_REQUIRES(v >= 0)
    CERASTES_ENSURES(v >= 0)
{
})

int use(void)
{
  int a[2] = {1, 2};
  CERASTES_GHOST(lem(a[0]));
  return a[1];
}
