// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 items 6 and 18 (audit round B2): main's owning global g, a loop that frees g by name and then stores NULL through the alias: verifies (the owner is the block or null at every back edge)
// Pre-registered from the auditor's probe mn_null_ok.c (verified, both modes, audit round B2, build/m4.5e2/audit-B2/clean), before any run on the recomposed joined build: verifies
#include <cerastes.h>
#include <stdlib.h>
#include <stddef.h>

CERASTES_OWNING static int *g = NULL;

int main(void)
{
  g = (int *)malloc(sizeof(int));
  if (g == NULL) {
    return 1;
  }
  *g = 1;
  int **pp = &g;
  [[maybe_unused]] int a[3] = {0, 0, 0};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (g != NULL) {
      a[i] = i;
    }
    free(g);
    *pp = NULL;
    i += 1;
  }
  return 0;
}
