#include <cerastes.h>
#include <stddef.h>
static int slot;
void bump(void)
    CERASTES_REQUIRES(cerastes_owns(slot) && slot < 10)
    CERASTES_ENSURES(cerastes_owns(slot) && slot == cerastes_old(slot) + 1);
