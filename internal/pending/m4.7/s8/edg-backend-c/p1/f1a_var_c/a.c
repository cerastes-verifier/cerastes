#include "h.h"
static int slot = 0;
int *where(void) { return &slot; }
