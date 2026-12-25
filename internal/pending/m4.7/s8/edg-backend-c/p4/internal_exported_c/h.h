#include <cerastes.h>
#include <stddef.h>
static int slot;
typedef void setter_fn(void)
    CERASTES_REQUIRES(cerastes_owns(slot)) CERASTES_ENSURES(cerastes_owns(slot) && slot == 0);
