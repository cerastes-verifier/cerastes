#include <cerastes.h>
#include <stddef.h>
static int slot;
#include "h.h"
int *where(void) CERASTES_ENSURES(r, r == &SLOT) { return &slot; }
