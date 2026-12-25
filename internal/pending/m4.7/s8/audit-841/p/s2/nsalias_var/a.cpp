namespace A { int slot; }
namespace Q = A;
#include "h.h"
int *where(void) { return &Q::slot; }
