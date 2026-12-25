#include <cerastes.h>
#include <stddef.h>
#ifndef A_C
#define A_C
#include "a.c"
int *where(void) { return &slot; }
#else
static int slot;
int *where(void)
    CERASTES_ENSURES(r, r == &slot);
#endif
