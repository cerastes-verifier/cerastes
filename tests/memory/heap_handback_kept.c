// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0047: a function that takes a block's ownership and hands it back only when `keep` is not 0 frees it in the other case
// Pre-registered (M4.8 session 2), before this file's first run: verified in both modes
#include <cerastes.h>
#include <stdlib.h>

void maybe_keep(int *p, int keep)
    CERASTES_REQUIRES(cerastes_owns_block(p))
    CERASTES_ENSURES(keep == 0 || cerastes_owns_block(p))
{
  if (keep == 0) {
    free(p);
  }
}
