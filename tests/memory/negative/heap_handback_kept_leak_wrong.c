// expect: error leak @ L15
// mode: c23, c++20
// twin: tests/memory/heap_handback_kept.c
// Pins: the user's guard `keep != 0` in the term by which the `return` leak row lets the ensured ownership of the block leave: without it the block counts as handed back where `keep == 0` too, and the leak is not reported
// Pre-registered (M4.8 session 2), before this file's first run: the one error at the closing brace
#include <cerastes.h>
#include <stdlib.h>

void maybe_keep(int *p, int keep)
    CERASTES_REQUIRES(cerastes_owns_block(p))
    CERASTES_ENSURES(keep == 0 || cerastes_owns_block(p))
{
  (void)p;
  (void)keep;
}  // <- here
