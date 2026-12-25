#include <cerastes.h>
#include <stddef.h>

static int slot;

int *where(void)
    CERASTES_ENSURES(r, r == &slot);  // <- here
