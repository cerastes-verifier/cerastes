// expect: error permission @ L22
// mode: c23, c++20
// twin: tests/memory/ptr_step_global_alias_loop.c
// Pins: 0065 items 17, 18 and 19 (H1 audit, brief item 5: g1): an n-slot block stored through an `int **` alias into an owning GLOBAL (`pp = &g`), then a loop over `g[i]`: the loop's owner rows report it, `permission` at the `while` (`this loop's invariant takes g as one object, but it may be an array`), one error (the other consumers of the alias path are heap_array_alias_global_*.c) (corrected once at the first run: the loop's entry owner rows are reported at the statement's first line, which in C++ is the first attribute, so the three-line form gave L24 in C23 and L22 in C++20; the annotations and the `while` now share one line, L22 in both modes; expect line moved from L24 to L22)
// Pre-registered from audit H1 (build/m4.5e2/s5/auditor-report-H1.md), before any run; probe g1_alias_global_loop.c; one error at the marked line; UNSURE: none beyond the probe (a test that VERIFIES is a STOP to report at once: an n-slot block hidden behind an alias in an owner)
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

CERASTES_OWNING static int *g = NULL;

int main(void)
{
  int n = 4;
  int *p = (int *)malloc(n * sizeof(int));
  if (p == NULL) {
    return 1;
  }
  int **pp = &g;
  *pp = p;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n) CERASTES_DECREASES(n - i) while (i < n) {  // <- here
    g[i] = i;
    i++;
  }
  free(g);
  g = NULL;
  return 0;
}
