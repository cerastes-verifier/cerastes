#include "h.h"
static int slot;
int *where(void) { return &slot; }
void user(void) { peek(); }
