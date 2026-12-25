#include <cerastes.h>
#include <stddef.h>
static int slot;
typedef void tick_fn(void)
    CERASTES_REQUIRES(cerastes_owns(slot) && slot < 100)
    CERASTES_ENSURES(cerastes_owns(slot) && slot == cerastes_old(slot) + 1);
#include "h.h"
void use(tick_fn *f)
    CERASTES_REQUIRES(f != NULL && cerastes_owns(slot) && slot == 0)
    CERASTES_ENSURES(cerastes_owns(slot) && slot == 1)
{ f(); }
