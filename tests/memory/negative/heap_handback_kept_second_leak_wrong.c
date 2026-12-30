// expect: error leak @ L19
// mode: c23, c++20
// twin: tests/memory/heap_handback_kept.c
// Pins: which block the `return` leak row lets leave where `keep != 0`: the one `p` points to and no other (the term's `offset_of(p) == 0 && t == tok(p)` beside its guard); without it every block is exempt there and the second one is lost without a report
// Pre-registered (M4.8 session 2), before this file's first run: the one error at the closing brace
#include <cerastes.h>
#include <stdlib.h>

void maybe_keep(int *p, int keep)
    CERASTES_REQUIRES(cerastes_owns_block(p))
    CERASTES_ENSURES(keep == 0 || cerastes_owns_block(p))
{
  if (keep == 0) {
    free(p);
  } else {
    int *q = (int *)malloc(sizeof(int));
    (void)q;
  }
}  // <- here
