// expect: error permission @ L42
// mode: c23, c++20
// twin: tests/memory/ptr_step_global_alias_loop.c
// Pins: 0065 items 6 and 18 (audit round B2): the same function with the owner holding the interior pointer at every back edge and not the start: it returns while owning global g does not hold its block: permission at the final return (first run, question 160: the row was registered one line late, at the closing brace)
// Pre-registered from the auditor's probe cg3_wrong.c (audit round B2, build/m4.5e2/audit-B2/clean; both modes, same row), before any run on the recomposed joined build
#include <cerastes.h>
#include <stdlib.h>
#include <stddef.h>

struct buf {
  int *q CERASTES_OWNING;
  int n;
};

CERASTES_OWNING static int *g = NULL;

int f(void)
    CERASTES_REQUIRES(cerastes_owns(g) && g == NULL)
    CERASTES_ENSURES(r, cerastes_owns(g))
{
  g = (int *)malloc(sizeof(int));
  if (g == NULL) {
    return -1;
  }
  *g = 1;
  int **pp = &g;
  int *start = *pp;
  int *in = start + 1;
  *pp = in;
  [[maybe_unused]] int a[3] = {0, 0, 0};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && *pp == in)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    *pp = start;
    a[i] = *start;
    int *tmp = (int *)malloc(sizeof(int));
    free(tmp);
    *pp = in;
    i += 1;
  }
  return 0;
}
