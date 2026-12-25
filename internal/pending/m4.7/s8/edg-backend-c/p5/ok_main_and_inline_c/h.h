#include <cerastes.h>
#include <stddef.h>
static int slot;
static inline void reset(void)
    CERASTES_REQUIRES(cerastes_owns(slot)) CERASTES_ENSURES(cerastes_owns(slot) && slot == 0)
{ slot = 0; }
