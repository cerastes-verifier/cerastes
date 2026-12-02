// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 items 6 and 18 (audit round B2): main's owning global g stepped through an int ** alias inside a loop, the owner holding the start at entry and at every back edge (invariant *pp == start) and the interior only inside the body: verifies (the loop allocates and frees a scratch block, so the back-edge leak row and the place term are emitted)
// Pre-registered from the auditor's probe cm3_ok.c (verified, both modes, audit round B2, build/m4.5e2/audit-B2/clean), before any run on the recomposed joined build: verifies
#include <cerastes.h>
#include <stdlib.h>
#include <stddef.h>

struct buf {
  int *q CERASTES_OWNING;
  int n;
};

CERASTES_OWNING static int *g = NULL;

int main(void)
{
  g = (int *)malloc(sizeof(int));
  if (g == NULL) {
    return 1;
  }
  *g = 1;
  int **pp = &g;
  int *start = *pp;
  int *in = start + 1;
  [[maybe_unused]] int a[3] = {0, 0, 0};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && *pp == start)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    *pp = in;
    a[i] = *start;
    int *tmp = (int *)malloc(sizeof(int));
    free(tmp);
    *pp = start;
    i += 1;
  }
  return 0;
}
