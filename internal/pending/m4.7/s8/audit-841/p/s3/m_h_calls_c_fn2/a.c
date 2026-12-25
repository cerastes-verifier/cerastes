#define NAME(x) slot
#include "h.h"
static int slot;
DECL;
int *where(void) { return &slot; }
