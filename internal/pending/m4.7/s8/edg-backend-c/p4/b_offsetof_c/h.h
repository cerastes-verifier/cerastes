#include <cerastes.h>
#include <stddef.h>
unsigned long where(void)
    CERASTES_ENSURES(r, r == (__builtin_offsetof(struct t, c[sizeof(buf)])) && r <= 4);
