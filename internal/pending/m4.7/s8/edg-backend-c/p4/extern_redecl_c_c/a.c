static int slot;
#include "h.h"
extern int slot;
int *where(void) { return &slot; }
