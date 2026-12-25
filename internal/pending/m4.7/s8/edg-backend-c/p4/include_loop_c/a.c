#include <cerastes.h>
#include <stddef.h>
#ifndef A_C
#define A_C
static int slot;
#include "h.h"
int *where(void) { return &slot; }
#endif
