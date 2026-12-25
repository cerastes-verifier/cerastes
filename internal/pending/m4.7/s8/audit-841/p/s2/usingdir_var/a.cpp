namespace A { int slot; }
using namespace A;
#include "h.h"
int *where(void) { return &slot; }
