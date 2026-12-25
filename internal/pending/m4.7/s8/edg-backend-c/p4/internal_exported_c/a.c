#include "h.h"
static void zero(void)
    CERASTES_REQUIRES(cerastes_owns(slot)) CERASTES_ENSURES(cerastes_owns(slot) && slot == 0)
{ slot = 0; }
setter_fn *get(void) CERASTES_ENSURES(r, r != NULL) { return zero; }
