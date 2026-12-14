// expect: error uninitialized @ L22
// expect: native-ok
// mode: c23, c++20
// twin: tests/memory/lemma_call_cell_argument.c
// Pins: 0074 item 18 (the cell not initialized): a malloc'd cell has no value, so reading it as a lemma call's argument fails the initialization row: one error, `uninitialized`, at the ghost statement (probe cellarg/c4.c)
// Pre-registered from the orchestrator's round 4 (probes cellarg/c1.c to c5.c on frozen/l2b: the encoder writes a null row, a held row and an initialization row before the call), before any run of these files: one error `uninitialized` at the marked line. UNSURE: `(int*)` is a cast of `malloc`'s result in C and C++ alike (the C probe had none); that vlibc's `<stdlib.h>` contract applies in both modes
#include <cerastes.h>
#include <stdlib.h>

CERASTES_LEMMA(void lem(int v)
    CERASTES_ENSURES(v == v + 0)
{
})

int use(void)
{
  int* q = (int*)malloc(sizeof(int));
  if (q == NULL)
  {
    return 0;
  }
  CERASTES_GHOST(lem(*q));  // <- here
  free(q);
  return 0;
}
