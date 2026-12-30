// expect: error permission @ L15
// mode: c23, c++20
// twin: tests/memory/heap_handback_kept.c
// Pins: the `return` checks the ownership that its `ensures` hands back under `keep != 0`: the block is freed in both cases, so where `keep != 0` the function does not own it
// Pre-registered (M4.8 session 2), before this file's first run: the one error at the closing brace, `permission`, the category of the map's row for the block's token at a return
#include <cerastes.h>
#include <stdlib.h>

void maybe_keep(int *p, int keep)
    CERASTES_REQUIRES(cerastes_owns_block(p))
    CERASTES_ENSURES(keep == 0 || cerastes_owns_block(p))
{
  (void)keep;
  free(p);
}  // <- here
