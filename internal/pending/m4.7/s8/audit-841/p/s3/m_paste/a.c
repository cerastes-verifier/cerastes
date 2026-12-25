#include "h.h"
static int my_slot;
DECL(my);
int *where(void) { return &my_slot; }
