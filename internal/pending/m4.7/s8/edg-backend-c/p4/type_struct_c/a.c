struct t { char c[1]; };
#include "h.h"
unsigned long where(void) { return sizeof(struct t); }
