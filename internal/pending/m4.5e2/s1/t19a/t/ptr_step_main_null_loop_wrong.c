// expect: error permission @ L30
// mode: c23, c++20
// twin: tests/memory/ptr_step_main_null_loop.c
// Pins: 0065 items 6 and 18 (audit round B2): the loop stores NULL through the alias with no free and no allocating call, so the block is lost: permission, reported at the end of the loop body ('the loop needs owning global g to point to a block the function holds, or to be null': the back-edge held row), at the loop's closing brace
// Pre-registered from the auditor's probe mn_null_wrong.c (audit round B2, build/m4.5e2/audit-B2/clean; both modes, same row), before any run on the recomposed joined build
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
    *pp = NULL;
    i += 1;
  }
  return 0;
}
