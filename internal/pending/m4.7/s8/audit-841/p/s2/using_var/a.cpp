namespace A { int slot; }
using A::slot;
#include "h.h"
int *where(void) { return &slot; }
