// expect: error leak @ L21
// expect: error null-dereference @ L21
// mode: c23, c++20
// twin: tests/memory/owning_local_free.c
// Pins: 0065 item 6 and item 18 (il-analyst-3's report 2, finding 9): an owning local stepped inside a loop, p++ in the body: the update still holds its block, so it is leak at the step ("assigning to owning p still holds its block"), the message the frozen binary gives for p = NULL in the same loop (build/m4.5e2/t9/o1.c: leak at the assignment, both modes, no other error); the loop's invariant needs no clause about p; the first run (question 160) also reports null-dereference at the same step (p++ in the loop adds to p, which the invariant does not say is non-null), a neighbouring row of the same line, registered beside the leak
// Pre-registered from record 0065 item 6 and a frozen-binary probe, before any run on the joined build
#include <cerastes.h>
#include <stdlib.h>
int loop_step(int n)
    CERASTES_REQUIRES(0 <= n && n < 3)
    CERASTES_ENSURES(r, r == 0 || r == -1)
{
  CERASTES_OWNING int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return -1;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p++;  // <- here
    i += 1;
  }
  free(p);
  return 0;
}
